#include <stdio.h>
#include <math.h>

#define IMAGE_HEIGHT 720
#define IMAGE_WIDTH 1280
#define SEGMENTS 140

struct point_f
{
    float x_;
    float y_;
};

struct color
{
    float r_, g_, b_;
};

struct cube_bezier_curve
{
    struct color curve_color_;
    struct point_f point_[4];
};

struct point_f get_bezier_point(float t, const struct cube_bezier_curve *curve);
float distance_points(const struct point_f *point_u, const struct point_f *point_v);
struct color get_color(const struct point_f *point, const struct point_f bezier_curve_points[],
                       const struct color *bezier_curve_color, int segments);
int to_byte(float value);

int main(void)
{
    struct point_f bezier_curve_point_segments[SEGMENTS];

    struct cube_bezier_curve curve = {
        {1.0f, 0.18f, 0.70f},
        {
            {0.06f, 0.80f},
            {0.28f, 0.08f},
            {0.70f, 0.96f},
            {0.94f, 0.22f}
        }
    };

    for (int i = 0; i < SEGMENTS; ++i) {
        float t = (float)i / (SEGMENTS - 1);
        bezier_curve_point_segments[i] = get_bezier_point(t, &curve);
    }

    printf("P3\n");
    printf("%d %d\n", IMAGE_WIDTH, IMAGE_HEIGHT);
    printf("255\n");

    for (int j = 0; j < IMAGE_HEIGHT; ++j) {
        for (int i = 0; i < IMAGE_WIDTH; ++i) {
            struct point_f point = {
                (float)i / (IMAGE_WIDTH - 1),
                (float)j / (IMAGE_HEIGHT - 1)
            };

            struct color color = get_color(&point, bezier_curve_point_segments, &curve.curve_color_, SEGMENTS);

            int r = to_byte(color.r_);
            int g = to_byte(color.g_);
            int b = to_byte(color.b_);

            printf("%d %d %d\n", r, g, b);
        }
    }

    return 0;
}

struct point_f get_bezier_point(float t, const struct cube_bezier_curve *curve)
{
    float a = 1.0f - t;
    float a2 = a * a;
    float a3 = a2 * a;
    float t2 = t * t;
    float t3 = t2 * t;

    struct point_f point;

    point.x_ = a3 * curve->point_[0].x_
             + 3.0f * a2 * t * curve->point_[1].x_
             + 3.0f * a * t2 * curve->point_[2].x_
             + t3 * curve->point_[3].x_;

    point.y_ = a3 * curve->point_[0].y_
             + 3.0f * a2 * t * curve->point_[1].y_
             + 3.0f * a * t2 * curve->point_[2].y_
             + t3 * curve->point_[3].y_;

    return point;
}

float distance_points(const struct point_f *point_u, const struct point_f *point_v)
{
    float dx = point_u->x_ - point_v->x_;
    float dy = point_u->y_ - point_v->y_;

    return sqrtf(dx * dx + dy * dy);
}

struct color get_color(const struct point_f *point, const struct point_f bezier_curve_points[],
                       const struct color *bezier_curve_color, int segments)
{
    float dist = 1.0f;

    for (int i = 0; i < segments; ++i) {
        float current_distance = distance_points(point, &bezier_curve_points[i]);

        if (current_distance < dist) {
            dist = current_distance;
        }
    }

    struct color background = {
        0.03f + 0.20f * point->x_,
        0.05f + 0.12f * point->y_,
        0.20f + 0.45f * (1.0f - point->x_)
    };

    float sigma = 0.055f;
    float wave = 0.5f + 0.5f * sinf((point->x_ * 10.0f + point->y_ * 16.0f));
    float weight = expf(-dist * dist / (2.0f * sigma * sigma)) * (0.80f + 0.20f * wave);

    struct color pixel_color = {
        background.r_ * (1.0f - weight) + bezier_curve_color->r_ * weight,
        background.g_ * (1.0f - weight) + bezier_curve_color->g_ * weight,
        background.b_ * (1.0f - weight) + bezier_curve_color->b_ * weight
    };

    return pixel_color;
}

int to_byte(float value)
{
    if (value < 0.0f) {
        value = 0.0f;
    }

    if (value > 1.0f) {
        value = 1.0f;
    }

    return (int)(value * 255.999f);
}