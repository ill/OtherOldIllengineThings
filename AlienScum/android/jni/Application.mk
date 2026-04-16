#TODO: figure this out
#APP_ABI := armeabi

#TODO: figure out if stlport is the one to use or the others
#android-ndk-r10/docs/Programmers_Guide/html/md_3__key__topics__libraries__c_p_l_u_s_p_l_u_s-_s_u_p_p_o_r_t.html
APP_STL := gnustl_shared
APP_CPPFLAGS := -fexceptions

APP_OPTIM := debug
