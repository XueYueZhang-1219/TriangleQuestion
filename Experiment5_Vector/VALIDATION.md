# 实验五验证记录

验证日期：2026-10-29。环境：Windows、本机Visual Studio 18 Community、MSVC v145、x64、C++14。

## 已完成的验证

1. 实际生成Experiment5_Vector.sln的Debug|x64配置，最终构建成功，编译警告级别Level4。
2. 独立验证程序检查正方形、长方形、圆形、三角形、梯形的面积和周长；基类指针/引用虚函数分派；答案误差判定；通过基类指针执行派生类析构。
3. 进行1000次重新生成练习；生成1001题验证容器超过实验四10题上限；测试非法删除位置、首项/中间/末项删除、200轮追加删除、逐项删到空、空题库删除、清空后重新追加及重复清空。
4. 对象/指针对比的实际输出符合预期：容器对象面积9、16，原对象修改后面积81；两种vector均正确清空。
5. CRT调试堆在上述对象作用域前后做检查，本次覆盖的正常执行路径没有检出堆分配差异。
6. 自动启动真实exe并通过标准输入操作菜单，验证12题生成、追加成13题、删除后位置前移且原题号保留、作答、回看、成绩、清空与重新追加。
7. 测试非数字、整数输入小数、数量0/1001、负数答案、空输入以及作答中输入结束；能够提示重新输入或正常退出。

验证程序结果：

```text
PASS: five shapes, pointer/reference dispatch, judging, destructor, regeneration, vector growth/erase, object/pointer demo, CRT heap balance
PASS: real menu add/delete/review/clear/demo, invalid input, empty and mid-answer EOF
```

验证辅助程序位于仓库外的_report_work，未混入实验提交。实验五项目引用均在本目录，不依赖这些辅助程序。

## 实际限制

- 当前配置可以生成并Ctrl+F5运行。本机试图开启链接调试信息时报告LNK1101：MSPDB140.DLL版本不匹配，使用Visual Studio开发环境初始化后仍然出现。最终沿用实验四不生成PDB的设置，避免阻碍运行。源码断点需要先修复本机C++调试组件并启用调试信息，具体见VISUAL_STUDIO_GITHUB.md。
- 未替用户在Visual Studio中执行手动上传，没有执行git add、commit或push，也没有声称远程已经更新。
- 未加入实验六的文件保存，退出后数据不会持久化。
- CRT检查覆盖此次正常执行测试，不代表对所有可能输入、内存耗尽或异常路径的形式化证明。
