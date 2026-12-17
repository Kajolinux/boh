
#include <gtk/gtk.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int vyber = 0;

char maps[][50] = {
    // prvy vyber - 6
    "EssenSteelworks", "Hill 400", "Port of Hamburg",
    "Whiteball", "Redball", "Road to Arnhem",

    // druhy vyber - 5
    "LienneForest", "Nordwind", "Angermünde",
    "Lanzerath Ambush", "Steppes",

    // treti vyber - 5
    "City 17", "Lienne Forest Winter",
    "Lorch Assault", "Vielsam", "General Mud",

    // strty vyber - 3
    "City 17 Winter", "LaGleize", "LazurFactory"
};


void tuk(GtkButton *button, gpointer data)
{
    GtkLabel *label = GTK_LABEL(data);

    int sloty = rand() % 19;
    int cislo;

    if (vyber == 0)
    {
        int kolkomap = sizeof(maps) / sizeof(maps[0]);
        cislo = rand() % kolkomap;
    }
    else
    {
        if (sloty < 8)
        {
            cislo = rand() % 6;
        }
        else if (sloty < 14)
        {
            cislo = rand() % 5 + 6;
        }
        else if (sloty < 18)
        {
            cislo = rand() % 5 + 11;
        }
        else
        {
            cislo = rand() % 3 + 16;
        }
    }

    // Debug output
    printf("Vyber: %d | Sloty: %d | Cislo: %d | Mapa: %s\n",
           vyber, sloty, cislo, maps[cislo]);

    gtk_label_set_text(label, maps[cislo]);
}


void ista_sanca(GtkButton *button, gpointer data)
{
    vyber = 0;

    gtk_label_set_text(GTK_LABEL(data), "ista sanca");
}


void kajov_balance(GtkButton *button, gpointer data)
{
    vyber = 1;

    gtk_label_set_text(GTK_LABEL(data), "kajov balance");
}


void davajkurvo(GtkApplication *app, gpointer data)
{
    GtkWidget *window = gtk_application_window_new(app);

    gtk_window_set_title(GTK_WINDOW(window), "Boh");
    gtk_window_set_default_size(GTK_WINDOW(window), 600, 350);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    GtkWidget *buttons = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 15);

    gtk_widget_set_margin_top(box, 20);
    gtk_widget_set_halign(buttons, GTK_ALIGN_CENTER);

    // Buttons
    GtkWidget *button1 = gtk_button_new_with_label("ista sanca");
    GtkWidget *button2 = gtk_button_new_with_label("kajov balance");
    GtkWidget *button3 = gtk_button_new_with_label("Tu chuju");

    // Labels
    GtkWidget *mode_label = gtk_label_new("ista sanca");
    GtkWidget *label = gtk_label_new("Cakam Chuju");

    gtk_widget_set_halign(button3, GTK_ALIGN_CENTER);
    gtk_label_set_justify(GTK_LABEL(label), GTK_JUSTIFY_CENTER);

    gtk_box_append(GTK_BOX(buttons), button1);
    gtk_box_append(GTK_BOX(buttons), button2);

    gtk_box_append(GTK_BOX(box), mode_label);
    gtk_box_append(GTK_BOX(box), buttons);
    gtk_box_append(GTK_BOX(box), button3);
    gtk_box_append(GTK_BOX(box), label);

    g_signal_connect(button1, "clicked",
                     G_CALLBACK(ista_sanca), mode_label);

    g_signal_connect(button2, "clicked",
                     G_CALLBACK(kajov_balance), mode_label);

    g_signal_connect(button3, "clicked",
                     G_CALLBACK(tuk), label);

    gtk_window_set_child(GTK_WINDOW(window), box);
    gtk_window_present(GTK_WINDOW(window));
}


int main(int argc, char **argv)
{
    srand(time(NULL));

    GtkApplication *app = gtk_application_new(
        "com.example.myapp",
        G_APPLICATION_DEFAULT_FLAGS
    );

    g_signal_connect(app, "activate",
                     G_CALLBACK(davajkurvo), NULL);

    int status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);

    return status;
}
