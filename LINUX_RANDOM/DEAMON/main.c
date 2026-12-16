#include <stdio.h>
#include <glib-2.0/glib.h>
#include <libnotify/notify.h>
int main(void)
{
    gboolean ret = notify_init("Appka");
    if (ret != TRUE)
    {
        fprintf(stderr, "init notify failed!\n");
        return 1;
    }

    NotifyNotification *n = notify_notification_new("Hello", "This is a notification", NULL);
    for (int i = 0; i < 200; i++)
    {
        notify_notification_show(n, NULL);
    }
    g_object_unref(n);
    
    notify_uninit();
    return 0;
}
