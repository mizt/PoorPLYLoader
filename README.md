### Supported PLY

#### Ours
```
property float x  
property float y  
property float z  
property float nx  
property float ny  
property float nz  
property uchar red  
property uchar green  
property uchar blue  
```
#### MeshLab
```
property double x  
property double y  
property double z  
property double nx  
property double ny  
property double nz  
property uchar red  
property uchar green  
property uchar blue  
property uchar alpha  
```

### Usage
```
#import "PoorPLYLoader.h"
```

```
pcl::PointCloud<pcl::PointXYZRGBNormal>::Ptr cloud = PoorPLYLoader(@"./test.ply");
if(cloud->data()) {
	NSLog(@"%ld",cloud->size());
}
```