# Lifox Math Reference Libraries

Lifox 的数学与数值计算参考源码集合，包含 Armadillo、Bandicoot、CARMA、cereal、ensmallen、MAGMA 和 mlpack。

- 本仓库由 Lifox 主仓库作为 Git 子模块引用。
- 所有上游子目录均已展开为普通源码，无需再次执行递归子模块初始化。
- 上游 URL、固定提交及展开关系见 [UPSTREAMS.md](./UPSTREAMS.md)。
- 各组件保留原有许可证；使用与再分发时请遵循对应目录中的许可文件。

## Kernel integration

`kernel/lifox_math.c` 是实际参与 Lifox 内核构建的 GPL-2.0-only 适配实现，提供：

- 基于内核 `get_random_bytes()` 的随机字节边界；
- 拒绝采样的无偏 `random_below` 与 Fisher-Yates 排列；
- swap 临时密钥材料生成、显式清零及每槽 IV 域分离。

它不将 C++、浮点、动态用户态运行时或自写 CSPRNG 链入 ring0。熵源与密码安全性依赖内核 CSPRNG；数学库不声称自己创造了额外熵。主仓库通过 `lib/lifox/lifox_math_adapter.c` 直接编译本目录，不复制实现。

其余上游目录继续作为算法与接口参考，不表示均已集成进 Lifox 内核。
