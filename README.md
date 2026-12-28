# OrbitLab · 第一周起步工程

个人练习版，包含 C++17 网格读取、Qt 6 小型预览器、合成模型、六项 CTest 检查、OrbitCheck 本地日志工具及三份记录模板。W01 的画面见 orbit.png。当前版本还没有连通块识别、编辑、撤销、模型接入与导出，这些留作后续练习。

## 在这台 Windows 电脑上开始

在新文件夹中解压，进入含 CMakeLists.txt 的 OrbitLab 文件夹打开 PowerShell。下列命令逐行执行。使用本机 Qt 6.8.3 MSVC 64 位与 Visual Studio 18 生成器，不混用系统 MinGW 或 Anaconda 的 Qt。

```powershell
$env:Path = 'C:\Qt\6.8.3\msvc2022_64\bin;' + $env:Path
cmake -S . -B build -G "Visual Studio 18 2026" -A x64 -DCMAKE_PREFIX_PATH=C:/Qt/6.8.3/msvc2022_64
python tools\check.py
.\build\Release\orbit_info.exe data\Orbit.obj
.\build\Release\orbit_view.exe
```

前三步确认输出成功再继续。check.py 会构建 Release、跑测试和读取样例。若配置失败，检查本机是否仍有上述 Qt 和编译器。每次日志保存在 artifacts 下的时间目录，test.log 应为 6 项通过。命令行应显示 vertices=438 faces=860。左键拖动旋转、滚轮缩放、双击复位。仅将 Qt 路径临时加入本次终端。没有安装 Qt 时，可在新构建目录以 -DORBIT_VIEWER=OFF 构建核心和测试，跳过界面。随附脚本按本机 VS 的 build/Release 目录编写。

## 第一晚的任务

1. 花 15 分钟跑通程序，画出 readObj 到 paintEvent 的数据流。关闭模型提示，先写下你认为应该保留的三件物体。
2. 旋转场景。假如有人说「去掉小东西」，你会追问哪一句？把答案写进 templates/decision.md 的副本。
3. 用纸笔算出两种错误策略，试着让 AI 找反例。全场有 5 个共享边连通块。星球 320 面、星环 512 面、卫星 20 面、碎片各 4 面。保留前三个后剩下 852 面，若压紧未引用顶点则有 430 个顶点。要求几何和连接关系也一致。
4. 新建一个本地版本库或用已有的版本管理工具保存起点。调试样例都放在新文件中，保留原文件。只把自己允许使用的练习文件提供给模型。

## 文件说明与已知边界

- src/mesh.hpp 中 Face 使用 0 起始索引，OBJ 文件的索引从 1 起。只接受空行、注释、三个有限坐标的 v、三个正整数且引用已出现顶点的 f。拒绝其他记录、重复索引与越界。输入坐标绝对值上限 10^6，最多 200 万顶点及 200 万面。暂未检查共线退化三角形，后续练习可补。没有处理法线、纹理、材质和完整 OBJ 语法。
- view.cpp 使用 QPainter、正交投影、背面剔除和按深度排序。预览颜色为演示规则，未写进 OBJ。小样例有意采用固定视口，非封闭、交叠或绕序反转的网格显示可能不正确。不要用它做几何正确性的唯一判据。orbit_view 默认只看构建时复制的 Orbit.obj。
- tools/build_sample.py 生成原创合成几何，默认 level 2，已有文件不覆盖。运行 python tools\build_sample.py big.obj --level 6 可生成 82460 面样例，先只用 orbit_info 验证，不直接塞给预览器。level 3 还有 1820 面。脚本的命令行输出必须给一个新路径。
- check.py 是起步检查器，尚未包含 AI 分析、性能比较、评分与产品验收。只在自建或已审阅的项目上执行。任一步非零即停止，先看 run.json 再看对应日志。后续可把去除路径和隐私信息后的摘要提供给现有编程助手，只让它解释并提出候选。测试器负责判定，人负责审阅。
- 不使用公司的源代码、设备数据、医疗数据或个人扫描件。首版以离线、自有合成素材为准。若后续分发，需另行核对第三方依赖、素材和模型的许可要求。

## 验证命令

```powershell
ctest --test-dir build -C Release --output-on-failure
.\build\Release\orbit_view.exe --snapshot my-first-preview.png
```

截图目标应使用尚不存在的新文件名。模板中 A 表示现有开发方式，B 表示相同模型加 OrbitCheck。用户端的手动和 AI 操作实验另记在 user-trial.csv，避免把两个问题的收益混在一起。
