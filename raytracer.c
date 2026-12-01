#include <stdio.h>
#include <math.h>
#include <stdlib.h>

typedef struct {
    double x;
    double y;
    double z;

}vec3;

void write_color(vec3 c) 
{
    int r = (int)(255 * c.x);
    int g = (int)(255 * c.y);
    int b = (int)(255 * c.z);

    printf("%d %d %d\n", r, g, b);
}

typedef struct {
    vec3 origin;
    vec3 direction;
} ray;

vec3 vec_add(vec3 a, vec3 b) 
{
    vec3 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
    return result;
}

vec3 vec_scale(vec3 v, double t)
{
    vec3 result;
    result.x = v.x * t;
    result.y = v.y * t;
    result.z = v.z * t;
    return result;
}

vec3 ray_at(ray r, double t)
{
    return vec_add(r.origin, vec_scale(r.direction, t));
}


vec3 vec_sub(vec3 a, vec3 b)
{
    vec3 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;

    return result;
}

double vec_dot(vec3 a, vec3 b)
{
    vec3 result;
    result.x = a.x * b.x;
    result.y = a.y * b.y;
    result.z = a.z * b.z;

    return result.x + result.y + result.z;

}

double hit_sphere(vec3 center, double radius, ray r)
{
    vec3 oc = vec_sub(r.origin, center);
    double a = vec_dot(r.direction, r.direction);
    double b = 2 * vec_dot(oc, r.direction);
    double c = vec_dot(oc, oc) - radius*radius;
    double discriminant = b*b - 4*a*c;

    if (discriminant < 0) {
        return -1;
    }
    else {
        return (-b - sqrt(discriminant)) / (2.0 * a);
    }


}

vec3 vec_unit(vec3 v){
    double length = sqrt(vec_dot(v, v));
    return vec_scale(v, 1.0/length);

}

ray make_ray(vec3 origin, vec3 direction) {
        ray result;
        result.origin = origin;
        result.direction = direction;
        return result;

}


int main()
{   
    /*vec3 color;

    color.x = 0.2;
    color.y = 0.5;
    color.z = 1.0;

    printf("%f %f %f\n", color.x, color.y, color.z);*/

    printf("P3\n");
    printf("256 256\n");
    printf("255\n");

    for (int row = 0; row < 256; row++) 
    {
        for (int col = 0; col < 256; col++)
        {   
            vec3 total = {0,0,0};
            //anti-aliasing
            for (int s = 0; s <16; s++)
            {   
                //nudging u and v
                double jx = (double)rand() / RAND_MAX;
                double jy = (double)rand() / RAND_MAX;
            

                double u = ((double)col + jx )/ 255 * 2 - 1;
                double v = 1 - ((double)row + jy) / 255 * 2;

                vec3 dir = {u,v,-1};
                double t = (v + 1) / 2;

                //camera ray r
                ray r;
                vec3 o = {0,0,0};
                r.origin = o;
                r.direction = dir;

                //sky color
                vec3 white = {1,1,1};
                vec3 blue = {0.5,0.7,1.0};
                vec3 color = vec_add(vec_scale(white, 1 - t), vec_scale(blue, t));

                vec3 center = {0,0,-1};
                vec3 red = {1,0,0};

                double hit_t = hit_sphere(center, 0.5, r); 
                vec3 ground_center = {0,-100.5,-1};
                double ground_hit = hit_sphere(ground_center,100,r);

                //ground
                if (hit_t >  0 && (ground_hit < 0 || hit_t < ground_hit)) {
                    vec3 hit = ray_at(r, hit_t);
                    vec3 N = vec_unit(vec_sub(hit, center));
                    vec3 L = {1,1,1};
                    L = vec_unit(L);
                    double brightness = vec_dot(N,L);
                    vec3 shade = {0.5 *(N.x + 1),0.5 *(N.y + 1),0.5 *(N.z + 1) };
                    color = shade;
                    if (brightness < 0) {
                        brightness = 0;
                    }
                    vec3 base = {1,0.2,0.2};
                    color = vec_scale(base, brightness);

                }
                else if (ground_hit > 0) {

                    vec3 ground_point = ray_at(r, ground_hit);
                    vec3 N = vec_unit(vec_sub(ground_point, ground_center));
                    vec3 L = {1,1,1};
                    L = vec_unit(L);

                    ray shadow_ray = make_ray(ground_point, L);

                    double ball_shadow = hit_sphere(center, 0.5, shadow_ray);

                    double brightness = vec_dot(N,L);

                    if (ball_shadow > 0) {
                        brightness = brightness * 0.3;
                    }

                    vec3 base = {0.6,0.5,0.3};
                    color = vec_scale(base, brightness);
                    

                }
            
                total = vec_add(total,color);

            }
            vec3 average = vec_scale(total, 1.0/16);
            write_color(average);



            
        }
    }


    /*vec3 p;
    p.x = 1;
    p.y = 2;
    p.z = 3;*/

    /*vec3 p = {1,2,3};
    vec3 q = {4,5,6};

    vec3 sum = vec_add(p,q);
    printf("%f %f %f\n", sum.x, sum.y, sum.z);
    
    vec3 l = {1,2,3};
    vec3 multiply = vec_scale(l,2);
    printf("%f %f %f\n", multiply.x, multiply.y, multiply.z);

    vec3 point = vec_add(p, vec_scale(q, 0.5));
    printf("%f %f %f\n", point.x, point.y, point.z);

    
    vec3 o = {0,0,0};
    vec3 d = {1,2,3};

    ray r;
    r.origin = o;
    r.direction = d;

    vec3 pt = ray_at(r,2);
    printf("%f %f %f\n", pt.x, pt.y, pt.z);*/


    /*vec3 pt1 = {4,5,6};
    vec3 pt2 = {1,2,3};


    vec3 subtract = vec_sub(pt1, pt2);
    printf("%f %f %f\n", subtract.x, subtract.y, subtract.z);

    vec3 dot1 = {1,2,3};
    vec3 dot2 = {4,5,6};

    printf("%f\n", vec_dot(dot1, dot2));*/


    /*vec3 t = {3,0,4};
    vec3 u = vec_unit(t);
    printf("%f %f %f\n", u.x, u.y, u.z);*/

}