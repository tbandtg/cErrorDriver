/** ***********************************************
 * @file cErrorDriverConfig.h
 * @brief Overridable configuration of the error driver.
 * @author Anthony Garza
 * @copyright All rights reserved 2026
*************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "commonMacros.h"
#ifndef C_ERROR_DRIVER_CONFIG_H
#define C_ERROR_DRIVER_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/** This is the error driver config you can define your own version of this,
 * but must include all configs.
 */
#ifndef CUSTOM_ERROR_DRIVER_CONFIG

    /**
     *  Common Errors are error codes that remain the same accross all drivers, 
     *  This should be defined in common types, but can be defined elswhere.
     *  This is used to lookup strings for those errors.
     */
    #ifndef END_OF_COMMON_ERRORS
        #define END_OF_COMMON_ERRORS                                      0x0020
    #endif
    /* Are we permanently stroing the error to memory. */
    #define WRITE_ERROR_TO_MEMORY                                       DEF_TRUE
    #define MAX_FILENAME_LENGTH_BYTES                                         52
    #ifndef ERROR_MESSAGE_FULL
        #define ERROR_MESSAGE_FULL                                          DEF_TRUE
    #endif

    /* If we have a full error message then no matter what we are logging the 
       whole message. */
    #if( ERROR_MESSAGE_FULL == DEF_TRUE )
        #ifndef LOG_FULL_ERROR_MESSAGE
            #define LOG_FULL_ERROR_MESSAGE                                  DEF_TRUE
        #endif
        #define LOG_FULL_ERROR_MESSAGE                                  DEF_TRUE
    #else
        #ifndef LOG_FULL_ERROR_MESSAGE
            #define LOG_FULL_ERROR_MESSAGE                              DEF_TRUE
        #endif
    #endif // LOG_FULL_ERROR_MESSAGE
    
    #ifndef ERROR_LOGGING
    #define ERROR_LOGGING                                               DEF_TRUE
    #endif

    #if ( ( LOG_FULL_ERROR_MESSAGE == DEF_TRUE ) && ( ERROR_LOGGING != DEF_TRUE ) )
    #undef ERROR_LOGGING
    #define ERROR_LOGGING                                               DEF_TRUE
    #endif
    
    #ifndef MAX_ERROR_MESSAGE_LENGTH_BYTES
        #if( ( ERROR_MESSAGE_FULL == DEF_TRUE ) || ( LOG_FULL_ERROR_MESSAGE == DEF_TRUE ) )
            #define MAX_ERROR_MESSAGE_LENGTH_BYTES                               100
        #else
            #define MAX_ERROR_MESSAGE_LENGTH_BYTES                                 1
        #endif  
    #endif // MAX_ERROR_MESSAGE_LENGTH_BYTES

    #ifndef VERIFY_MEMORY_WRITE
        #define VERIFY_MEMORY_WRITE                                       DEF_TRUE
    #endif // Verify Memory Write
/* sErrorCompact_t is forced to this alignment (and, as a consequence, padded so its
 * size is a multiple of it too -- see cErrorDriverPub.h's comment on sErrorCompact_t
 * for why).  */
#ifndef ERROR_STRUCT_ALIGNMENT_BYTES
#define ERROR_STRUCT_ALIGNMENT_BYTES                                        4
#endif

#endif // CUSTOM_ERROR_DRIVER_CONFIG

    
#ifdef __cplusplus
}  /* extern "C" */
#endif

#endif /* C_ERROR_DRIVER_CONFIG_H */