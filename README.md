# raytracer

A small CPU path tracer written in `C++`

    ./render.sh                     # 1200px, 256 spp
    ./render.sh -w 600 -s 32        # quick preview

## Layout

    src/core     vectors, rays, boxes, rng
    src/geom     shapes, fog, BVH
    src/shade    textures, noise, materials
    src/render   camera, integrator, thread pool, film
    src/scene    scene container and the study

## Credits

Started from the ideas in *Ray Tracing in One Weekend* and *The Next Week*
(Shirley, Black, Hollasch). Image IO is stb.
