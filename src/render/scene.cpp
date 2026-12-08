#include "scene.h"

#include <limits>
#include <utility>

#include "material/material.h"

Scene::Scene(const Light &light, const Colour &background, double ambient)
    : light_(light), background_(background), ambient_(ambient) {}

void Scene::addShape(std::unique_ptr<Shape> shape)
{
    shapes_.push_back(std::move(shape));
}

void Scene::setMaxReflections(unsigned int maxReflections)
{
    maxReflections_ = maxReflections;
}

std::optional<HitInfo> Scene::nearestHit(const Ray &ray) const
{
    std::optional<HitInfo> closest;
    double minT = std::numeric_limits<double>::infinity();

    for (const auto &shape : shapes_)
    {
        const auto hit = shape->isHitBy(ray);
        if (hit.has_value() && hit->t < minT)
        {
            minT = hit->t;
            closest = hit;
        }
    }
    return closest;
}

Colour Scene::shadeLocally(const HitInfo &hit) const
{
    const Colour ambientColour =
        hit.material->shade(hit, Light(hit.normal, light_.colour())) * ambient_;

    const Ray shadowRay(hit.point, light_.direction());
    if (nearestHit(shadowRay).has_value())
    {
        return ambientColour;
    }

    return ambientColour + hit.material->shade(hit, light_) * (1.0 - ambient_);
}

Colour Scene::trace(const Ray &ray, unsigned int depth) const
{
    const auto hit = nearestHit(ray);
    if (!hit.has_value())
    {
        return background_;
    }

    if (hit->material == nullptr)
    {
        return Colour(1.0, 1.0, 1.0);
    }

    const Colour local = shadeLocally(*hit);
    const double reflectivity = hit->material->reflectivity();
    if (reflectivity <= 0.0 || depth >= maxReflections_)
    {
        return local;
    }

    const Vector bounced = ray.direction().normalised().reflect(hit->normal);
    const Colour reflected = trace(Ray(hit->point, bounced), depth + 1);
    return local * (1.0 - reflectivity) + reflected * reflectivity;
}
