#include <stdio.h>

#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

#include "geojson.h"

/////////////////////////////////////////////////////////////////////////////////////////////////////
//main
/////////////////////////////////////////////////////////////////////////////////////////////////////

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stdout, "usage : ./parser <GEOJSON file>\n");
        return 1;
    }

    geojson_t geojson = {};
    if (geojson_convert(&geojson, argv[1]) < 0) {
        return 1;
    }

#if 1
    ///////////////////////////////////////////////////////////////////////////////////////
    //render geojson
    ///////////////////////////////////////////////////////////////////////////////////////

    fprintf(stdout, "\n");

    size_t size_features = arrlen(geojson.m_feature);
    for (size_t idx_fet = 0; idx_fet < size_features; idx_fet++) {
      feature_t feature = geojson.m_feature[idx_fet];

      printf("NAME: \"%s\" [%ld/%ld]\n", feature.m_name, idx_fet+1, size_features);

      size_t size_geometry = arrlen(feature.m_geometry);
      for (size_t idx_geo = 0; idx_geo < size_geometry; idx_geo++) {
        geometry_t geometry = feature.m_geometry[idx_geo];

        printf("  GEOMETRY TYPE: \"%s\" [%ld/%ld]\n", geometry.m_type, idx_geo+1, size_geometry);

        size_t size_pol = arrlen(geometry.m_polygons);
        for (size_t idx_pol = 0; idx_pol < size_pol; idx_pol++) {
          polygon_t polygon = geometry.m_polygons[idx_pol];
          size_t size_crd = arrlen(polygon.m_coord);

          if (size_crd == 0) {
            continue;
          }

          /*std::vector<*/double *lat = NULL;
          /*std::vector<*/double *lon = NULL;

          for (size_t idx_crd = 0; idx_crd < size_crd; idx_crd++) {
            arrput(lat, polygon.m_coord[idx_crd].y);
            arrput(lon, polygon.m_coord[idx_crd].x);
          }

          ///////////////////////////////////////////////////////////////////////////////////////
          //render each polygon as a vector of vertices
          ///////////////////////////////////////////////////////////////////////////////////////

          if (strcmp(geometry.m_type, "Point") == 0) {
              printf("    [Point] [%ld/%ld/%ld]\n", idx_pol+1, size_pol, size_crd);

              // since we are dealing with points idx_crd showld be 1
              // so the index could be just 0, with no loop
              for (int idx_crd = 0; idx_crd < size_crd; ++idx_crd) {
                  printf("      %f, %f\n", lat[idx_crd], lon[idx_crd]);
              }
          }
          else if (strcmp(geometry.m_type, "Polygon") == 0) {
              printf("    [Polygon] [%ld/%ld/%ld]\n", idx_pol+1, size_pol, size_crd);

              for (int idx_crd = 0; idx_crd < size_crd; ++idx_crd) {
                  printf("      %f, %f\n", lat[idx_crd], lon[idx_crd]);
              }
          }
          else if (strcmp(geometry.m_type, "MultiPolygon") == 0) {
              printf("    [MultiPolygon] [%ld/%ld/%ld]\n", idx_pol+1, size_pol, size_crd);

              for (int idx_crd = 0; idx_crd < size_crd; ++idx_crd) {
                  printf("      %f, %f\n", lat[idx_crd], lon[idx_crd]);
              }
          }

          arrfree(lat);
          arrfree(lon);

        }  //idx_pol
      } //idx_geo
    } //idx_fet
#endif

    for (int i = 0; i < arrlen(geojson.m_feature); ++i) {
        for (int j = 0; j < arrlen(geojson.m_feature[i].m_geometry); ++j) {
            for (int k = 0; k < arrlen(geojson.m_feature[i].m_geometry[j].m_polygons); ++k) {
                arrfree(geojson.m_feature[i].m_geometry[j].m_polygons[k].m_coord);
            }
            arrfree(geojson.m_feature[i].m_geometry[j].m_polygons);
            free(geojson.m_feature[i].m_geometry[j].m_type);
        }
        arrfree(geojson.m_feature[i].m_geometry);
        free(geojson.m_feature[i].m_name);
    }
    arrfree(geojson.m_feature);

    return 0;
}
