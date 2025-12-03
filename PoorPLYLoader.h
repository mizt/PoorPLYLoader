#import <Foundation/Foundation.h>
#import <pcl/point_types.h>
#import <pcl/point_cloud.h>

pcl::PointCloud<pcl::PointXYZRGBNormal>::Ptr PoorPLYLoader(NSString *path) {

    NSData *ply = [[NSData alloc] initWithContentsOfFile:path];
    if(ply) { 
        unsigned char *bytes = (unsigned char *)[ply bytes];
        unsigned long length = [ply length];
        int element_vertex = 0;
        int seek = 0;
        for(; seek<length; seek++) {
            unsigned int tmp = *((unsigned int *)(bytes+seek));
            if(tmp==0x20786574) {
                seek+=4;
                NSMutableString *tmp = [NSMutableString stringWithString:@""];
                while(true) {
                    [tmp appendString:[NSString stringWithFormat:@"%c",*(bytes+seek)]];
                    if(0x0A == *(bytes+seek+1)) {
                        element_vertex = [tmp intValue];
                        break;
                    }
                    else {
                        seek++;
                    }
                }
            }
            else if(tmp==0x0A726564) { // der\n
                seek+=4;
                break;
            }
        }
        
        //NSLog(@"%d",element_vertex);
        //NSLog(@"%f",(length-seek)/(float)element_vertex);
        
        if((length-seek)/(float)element_vertex==27.f) {
            
            pcl::PointCloud<pcl::PointXYZRGBNormal>::Ptr cloud(
                new pcl::PointCloud<pcl::PointXYZRGBNormal>(element_vertex,1)
            );
            cloud->is_dense = false;
            for(int n=0; n<element_vertex; n++) {
                
                unsigned char *data = (unsigned char *)(bytes+seek+27*n);
            
                pcl::PointXYZRGBNormal *point = &cloud->at(n);
                
                point->x = *(float *)(data);
                point->y = *(float *)(data+8);
                point->z = *(float *)(data+16);
                
                point->normal_x = *(float *)(data+12);
                point->normal_y = *(float *)(data+16);
                point->normal_z = *(float *)(data+20);
                
                point->r = *(data+24);
                point->g = *(data+25);
                point->b = *(data+26);
            }
            
            return cloud;
        }
        else if((length-seek)/(float)element_vertex==52.f) {
            
            pcl::PointCloud<pcl::PointXYZRGBNormal>::Ptr cloud(
                new pcl::PointCloud<pcl::PointXYZRGBNormal>(element_vertex,1)
            );
            cloud->is_dense = false;
            
            for(int n=0; n<element_vertex; n++) {
                
                unsigned char *data = (unsigned char *)(bytes+seek+52*n);
                
                pcl::PointXYZRGBNormal *point = &cloud->at(n);
                
                point->x = (float)(*(double *)(data));
                point->y = (float)(*(double *)(data+8));
                point->z = (float)(*(double *)(data+16));
                
                point->normal_x = (float)(*(double *)(data+24));
                point->normal_y = (float)(*(double *)(data+32));
                point->normal_z = (float)(*(double *)(data+40));
                
                point->r = *(data+48);
                point->g = *(data+49);
                point->b = *(data+50);
            }
            
            return cloud;
        }
    }
    
    pcl::PointCloud<pcl::PointXYZRGBNormal>::Ptr err(new pcl::PointCloud<pcl::PointXYZRGBNormal>);
    return err;
}


