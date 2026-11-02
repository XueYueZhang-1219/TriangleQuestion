# 在 Visual Studio 中运行并上传到现有 GitHub 仓库

本机已有仓库：`C:\Users\zxy81\Desktop\c++\TriangleQuestion`。实验四位于其子文件夹`Experiment4_Polymorphism`。本次检查时当前分支为`master`，远程`origin`已指向：

https://github.com/XueYueZhang-1219/TriangleQuestion.git

这是Visual Studio完整IDE的操作说明，不是Visual Studio Code的操作说明。菜单名称可能因语言和版本略有不同。本机安装了Visual Studio 18 Community和v145 C++工具集。

## 一 打开与运行

1. 启动Visual Studio，选择“打开项目或解决方案”。
2. 打开`C:\Users\zxy81\Desktop\c++\TriangleQuestion\Experiment4_Polymorphism\Experiment4_Polymorphism.sln`。也可以在资源管理器双击该sln。
3. 工具栏选择`Debug`、`x64`。
4. 菜单“生成”→“生成解决方案”，等待输出显示成功。
5. 按`Ctrl+F5`运行。若使用F5进入调试，按F9设置断点，F10逐过程，F11进入函数。
6. 在程序里依次选择1生成题目、2答题、4回看、5看成绩、0退出。

工程已设置`/utf-8`，Windows控制台也设置UTF-8。若另一台电脑只有Visual Studio 2022，右键项目→属性→配置属性→常规，把平台工具集切换为已安装的`v143`；Windows SDK也选择本机可用版本。若未安装C++工具，请在Visual Studio Installer添加“使用C++的桌面开发”。

## 二 先认识四个概念

| 名称 | 含义 |
| --- | --- |
| 解决方案sln | Visual Studio打开和组织项目的入口 |
| 项目vcxproj | 编译哪些源文件、使用什么编译选项 |
| 本地Git仓库 | 电脑上带版本历史的文件夹，即TriangleQuestion |
| 远程GitHub仓库 | 网页上的仓库，接收本地推送的提交 |

新实验独立成一个解决方案，不妨碍它和前三个实验共用同一个Git仓库。打开实验四sln，并不意味着必须另建Git仓库。也不需要在GitHub网页逐个上传源文件。

## 三 只暂存本次实验四相关文件

1. 在Visual Studio中打开“视图”→“Git更改”，或从“Git”菜单进入相应窗口。
2. 确认活动仓库是`TriangleQuestion`，活动分支是`master`；若你之后主动切换过分支，以当前有意选择的分支为准。
3. 在“更改”里查看`Experiment4_Polymorphism`下的新文件，以及仓库根目录`README.md`的实验四索引更新。
4. 将本次实验四目录和根README逐项“暂存”。若界面按文件列出，可以多选本次文件后暂存。
5. 本次操作之前，实验一的`TriangleQuestion.h`和`TriangleQuestion.cpp`已有未提交修改。这些仍然保留在“更改”中；本次实验四提交使用“提交暂存的更改”，避免误把它们一起提交。
6. `.vs`、`x64/Debug`、`x64/Release`、exe、obj、pdb等是本机生成结果，现有.gitignore会排除；提交源码、sln、vcxproj和文档即可。

## 四 提交并推送

1. 在提交消息输入：`完成实验四：用虚函数和基类指针数组实现图形题库`。
2. 点击“提交暂存的更改”（Commit Staged）。暂存区就是这一次要进入版本历史的文件。
3. 提交成功后，选择“Git”→“推送”（Push），或Git更改窗口向上箭头。Commit只更新本地历史，Push才上传到GitHub。
4. 如果要求登录GitHub，使用对上述仓库有写入权限的账号，并按Visual Studio的登录流程完成授权。
5. 如果提示远程已有新提交，先获取并检查，再按界面执行拉取；出现冲突时先处理冲突、重新生成验证，然后推送。不要为省事使用强制推送。若实验一未提交修改阻碍拉取，先把它们单独提交，或用Visual Studio暂存/储藏该工作，之后再恢复。
6. 在浏览器打开仓库网页，查看本次提交及`Experiment4_Polymorphism`目录，确认至少含三个cpp、两个h、sln、vcxproj与说明文档。

本次准备工作没有替你执行Commit或Push；这些步骤由你在本地IDE中完成。

## 五 可选的命令行核对

若只想核对位置和远程，在Visual Studio终端或PowerShell执行以下只读命令：

```powershell
git -C 'C:\Users\zxy81\Desktop\c++\TriangleQuestion' status --short
git -C 'C:\Users\zxy81\Desktop\c++\TriangleQuestion' remote -v
git -C 'C:\Users\zxy81\Desktop\c++\TriangleQuestion' branch --show-current
```

若明确选择用终端完成同一操作，先确认没有其他已暂存文件，再执行：

```powershell
Set-Location -LiteralPath 'C:\Users\zxy81\Desktop\c++\TriangleQuestion'
git add -- Experiment4_Polymorphism README.md
git diff --cached --stat
git commit -m '完成实验四：虚函数与基类指针数组'
git push origin master
```

不要把远程仓库名TriangleQuestion误认为必须只放三角形代码；同一课程的多个实验放在不同子目录就可以。

操作依据：[Microsoft Visual Studio 推送说明](https://learn.microsoft.com/en-us/visualstudio/version-control/git-push-remote)。
