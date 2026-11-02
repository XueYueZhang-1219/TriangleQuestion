# 在Visual Studio运行实验五并上传GitHub

这是Visual Studio完整IDE的步骤。本机已有仓库为：
`C:\Users\zxy81\Desktop\c++\TriangleQuestion`

远程origin已经指向：https://github.com/XueYueZhang-1219/TriangleQuestion.git
检查时分支为master。实验五是同一仓库中的新目录，不必新建GitHub仓库。

## 打开与调试

1. Visual Studio选择“打开项目或解决方案”。
2. 打开`C:\Users\zxy81\Desktop\c++\TriangleQuestion\Experiment5_Vector\Experiment5_Vector.sln`。
3. 选Debug、x64，菜单“生成”→“生成解决方案”。
4. Ctrl+F5运行。先选9观察对象/指针对比，再按STUDY_GUIDE.md中的演示顺序操作。
5. 当前工程优先用于Ctrl+F5运行：本机开启链接调试信息会报MSPDB140.DLL版本不匹配，故沿用实验四的不生成PDB设置。若要断点调试，先在Visual Studio Installer修复C++调试组件，再在项目属性启用C/C++调试信息格式/Zi和链接器调试信息/DEBUG，重新生成后用F9、F5、F10、F11；观察questions.size()与nextQuestionId。

工程已设置UTF-8。若在另一台只有Visual Studio 2022的电脑打开，右键项目→属性→配置属性→常规，将平台工具集改为已安装的v143，Windows SDK选择本机可用版本。缺少C++工具时，在Visual Studio Installer添加“使用C++的桌面开发”。

## 先检查本次提交的范围

1. 打开“视图”→“Git更改”，确认仓库TriangleQuestion和你要使用的分支。
2. 实验五源码、项目、说明文档都在`Experiment5_Vector`。根README新增实验五入口。
3. 本次工作开始前，实验一TriangleQuestion.h/.cpp、根README已有修改，实验四整个目录也尚未提交。不要直接选择“全部提交”。
4. 暂存实验五整个目录。对根README，如果熟悉逐行暂存，可只暂存实验五索引；否则本次可先不暂存根README，它不影响实验五程序运行，待各实验分别整理后再提交。
5. exe、obj、pdb、x64、.vs属于构建结果，由现有.gitignore排除。上传源码、sln、vcxproj和文档即可。_report_work中的验证脚本不在仓库内，无需复制进实验提交。
6. 仓库若尚未提交实验四，想按实验顺序留历史，可以先单独暂存实验四目录，提交“完成实验四：多态性与虚函数”；再暂存实验五，提交实验五。实验四和五的源码各自独立，实验五不依赖引用实验四目录。

## 提交和推送

1. 在“Git更改”中检查“暂存的更改”，只出现你这一次准备提交的内容。
2. 消息填写：`完成实验五：模板和vector题库的增加删除与资源清理`。
3. 选择“提交暂存的更改”。Commit记录在本地，还没有上传。
4. 选择“Git”→“推送”，或Git更改窗口中的推送按钮。登录对目标仓库有写权限的GitHub账号。Push才会上传到远程。
5. 若远程领先，先获取、检查并拉取，解决冲突后重新生成再推送。不要强制推送。未提交修改阻碍拉取时，使用储藏保存后拉取并恢复，或者先分别整理成合适的提交。
6. 打开GitHub仓库网页，查看最新提交及Experiment5_Vector目录，确认源码和项目文件已出现。

## 可选终端方式

先确认没有其他已暂存文件，再使用以下命令。这里故意只暂存实验五目录，保留实验一、四及根README的已有工作给你分别处理。

```powershell
Set-Location -LiteralPath 'C:\Users\zxy81\Desktop\c++\TriangleQuestion'
git status --short
git diff --cached --stat
git add -- Experiment5_Vector
git diff --cached --stat
git commit -m '完成实验五：模板和vector容器'
git push origin master
```

如果你有意切换了分支，应把master换成你的实际分支。不要把Git更改里的“暂存”与临时保存工作的“储藏”混为一谈。

本次已创建工程并编译验证，没有替你执行git add、commit或push，方便你在本地IDE完成并熟悉这一流程。

官方操作参考：[Visual Studio推送远程分支](https://learn.microsoft.com/en-us/visualstudio/version-control/git-push-remote)。

