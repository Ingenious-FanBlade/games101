#include <algorithm>
#include <cassert>
#include <chrono>
#include "BVH.hpp"

BVHAccel::BVHAccel(std::vector<Object*> p, int maxPrimsInNode,
                   SplitMethod splitMethod)
    : maxPrimsInNode(std::min(255, maxPrimsInNode)), splitMethod(splitMethod),
      primitives(std::move(p))
{
    auto start = std::chrono::system_clock::now();
    if (primitives.empty())
        return;

    root = recursiveBuild(primitives);

    auto stop = std::chrono::system_clock::now();
    std::cout << "\rBVH Generation complete: \nTime taken: " << std::chrono::duration_cast<std::chrono::milliseconds>(stop - start).count() << " milliseconds\n";
}

BVHBuildNode* BVHAccel::recursiveBuild(std::vector<Object*> objects)
{
    BVHBuildNode* node = new BVHBuildNode();

    // Compute bounds of all primitives in BVH node
    Bounds3 bounds;
    for (int i = 0; i < objects.size(); ++i)
        bounds = Union(bounds, objects[i]->getBounds());
    if (objects.size() == 1) {
        // Create leaf _BVHBuildNode_
        node->bounds = objects[0]->getBounds();
        node->object = objects[0];
        node->left = nullptr;
        node->right = nullptr;
        return node;
    }
    else if (objects.size() == 2) {
        node->left = recursiveBuild(std::vector{objects[0]});
        node->right = recursiveBuild(std::vector{objects[1]});

        node->bounds = Union(node->left->bounds, node->right->bounds);
        return node;
    }
    else {
        auto beginning = objects.begin();
        auto middling = objects.begin();
        auto ending = objects.end();

        Bounds3 centroidBounds;
        for (int i = 0; i < objects.size(); ++i)
            centroidBounds =
                Union(centroidBounds, objects[i]->getBounds().Centroid());
        int dim = centroidBounds.maxExtent();
        switch (dim) {
        case 0:
            std::sort(objects.begin(), objects.end(), [](auto f1, auto f2) {
                return f1->getBounds().Centroid().x <
                       f2->getBounds().Centroid().x;
            });
            break;
        case 1:
            std::sort(objects.begin(), objects.end(), [](auto f1, auto f2) {
                return f1->getBounds().Centroid().y <
                       f2->getBounds().Centroid().y;
            });
            break;
        case 2:
            std::sort(objects.begin(), objects.end(), [](auto f1, auto f2) {
                return f1->getBounds().Centroid().z <
                       f2->getBounds().Centroid().z;
            });
            break;
        }
        
        if(splitMethod == SplitMethod::NAIVE){
            middling+=(objects.size()/2);
        }
        else{
            std::vector<Bounds3> left{Bounds3{}};
            std::vector<Bounds3> right{Bounds3{}};
            
            // 构造前缀和后缀数组
            for(auto& ob:objects){
                left.push_back(Union(left.back(),ob->getBounds()));
            }
            for(int i = objects.size()-1;i>=0;i--){
                right.push_back(Union(right.back(),objects[i]->getBounds()));
            }

            // 遍历前缀和后缀数组
            double cost = std::numeric_limits<double>::max();
            int length = objects.size();
            int sliceIndex = 0;
            for(size_t i = 1;i<length;i++){
                double c = left[i].SurfaceArea()*i+right[length-i].SurfaceArea()*(length-i);
                if(c<cost){
                    cost = c;
                    sliceIndex = i;
                }
            }
            middling+=sliceIndex;
        }


        auto leftshapes = std::vector<Object*>(beginning, middling);
        auto rightshapes = std::vector<Object*>(middling, ending);

        assert(objects.size() == (leftshapes.size() + rightshapes.size()));

        node->left = recursiveBuild(leftshapes);
        node->right = recursiveBuild(rightshapes);

        node->bounds = Union(node->left->bounds, node->right->bounds);
    }

    return node;
}

Intersection BVHAccel::Intersect(const Ray& ray) const
{
    Intersection isect;
    if (!root)
        return isect;
    isect = BVHAccel::getIntersection(root, ray);
    return isect;
}

Intersection BVHAccel::getIntersection(BVHBuildNode* node, const Ray& ray) const
{
    // TODO Traverse the BVH to find intersection

    if(node->bounds.IntersectP(ray,ray.direction_inv)){
        if(node->object==nullptr){
            auto collisionLeft = getIntersection(node->left,ray);
            auto collisionRight = getIntersection(node->right,ray);
            return collisionLeft.distance>collisionRight.distance?collisionRight:collisionLeft;
        }
        else{
            return node->object->getIntersection(ray);
        }
    }
    else{
        Intersection intersection{};
        return intersection;
    }

}