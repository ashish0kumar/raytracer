<h1 align="center">raytracer</h1>

<p align="center">
    A small CPU path tracer written in <code>C++</code>
</p>

<p align="center">
    <img src="renders/study.png" width="60%" />
</p>

## Commands

    ./render.sh                     # 1200px, 256 spp
    ./render.sh -w 600 -s 32        # quick preview

## Layout

    src/core     vectors, rays, boxes, rng
    src/geom     shapes, fog, BVH
    src/shade    textures, noise, materials
    src/render   camera, integrator, thread pool, film
    src/scene    scene container and the study

## Credits

Started from the ideas in [*Ray Tracing in One Weekend*](https://raytracing.github.io/books/RayTracingInOneWeekend.html) and [*The Next Week*](https://raytracing.github.io/books/RayTracingTheNextWeek.html)  
Image IO is stb

<br>

<p align="center">
	<img src="https://raw.githubusercontent.com/catppuccin/catppuccin/main/assets/footers/gray0_ctp_on_line.svg?sanitize=true" />
</p>

<p align="center">
        <i><code>&copy 2025-present <a href="https://github.com/ashish0kumar">Ashish Kumar</a></code></i>
</p>

<div align="center">
<a href="https://github.com/ashish0kumar/voxcii/blob/main/LICENSE"><img src="https://img.shields.io/github/license/ashish0kumar/voxcii?style=for-the-badge&color=CBA6F7&logoColor=cdd6f4&labelColor=302D41" alt="LICENSE"></a>&nbsp;&nbsp;
</div>
