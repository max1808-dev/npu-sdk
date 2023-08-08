#ifndef _CONFIG_H
#define _CONFIG_H

// #define DEBUG

#ifdef DEBUG
#define debug(argc, argv...) ({printf(argc, ##argv);})
#else
#define debug(argc, argv...)
#endif

#endif