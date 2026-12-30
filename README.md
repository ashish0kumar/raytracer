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
