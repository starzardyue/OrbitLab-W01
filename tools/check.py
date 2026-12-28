"""OrbitCheck W01: local evidence for an already configured trusted build."""
from datetime import datetime
from pathlib import Path
import json, subprocess, time, sys

root=Path(__file__).resolve().parents[1]
build=root/"build"
run=root/"artifacts"/datetime.now().strftime("%Y%m%d-%H%M%S-%f")
run.mkdir(parents=True)
steps=[
  ("build",["cmake","--build",str(build),"--config","Release","--parallel","4"]),
  ("test",["ctest","--test-dir",str(build),"-C","Release","--no-tests=error","--output-on-failure"]),
  ("sample",[str(build/"Release"/"orbit_info.exe"),"data/Orbit.obj"])
]
rows=[]
for name,cmd in steps:
    start=time.perf_counter()
    try:
        p=subprocess.run(cmd,cwd=root,capture_output=True,timeout=180,shell=False)
        code=p.returncode
        output=p.stdout+b"\n"+p.stderr
    except subprocess.TimeoutExpired as err:
        code=124
        output=(err.stdout or b"")+(err.stderr or b"")+b"\nTIMEOUT"
    except OSError as err:
        code=127
        output=str(err).encode()
    elapsed=round(time.perf_counter()-start,3)
    (run/f"{name}.log").write_bytes(output)
    rows.append(dict(step=name,command=cmd,seconds=elapsed,exit_code=code))
    print(name,code,elapsed,"s")
    if code:break
ok=len(rows)==len(steps) and all(r['exit_code']==0 for r in rows)
(run/"run.json").write_text(json.dumps(dict(passed=ok,steps=rows),ensure_ascii=False,indent=2),encoding="utf8")
print(run)
sys.exit(0 if ok else 1)
