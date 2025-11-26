#include <gtk/gtk.h>
#include <stdlib.h>

typedef struct
{
    GtkWidget *label; // display
    int primo;
    int secondo;
    char operazione; // '+', '-', '*', '/'
    gboolean operazione_in_corso;
} CalcState;

// Callback numeri
static void manage_Number(GtkWidget *widget, gpointer user_data)
{
    CalcState *state = (CalcState *)user_data;
    int numero = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(widget), "numero"));

    const gchar *current = gtk_label_get_text(GTK_LABEL(state->label));
    char new_text[256];

    if (state->operazione_in_corso)
    {
        sprintf(new_text, "%d", numero);
        state->operazione_in_corso = FALSE;
    }
    else
    {
        sprintf(new_text, "%s%d", current, numero);
    }

    gtk_label_set_text(GTK_LABEL(state->label), new_text);
}

// Callback operazioni
static void manage_Operation(GtkWidget *widget, gpointer user_data)
{
    CalcState *state = (CalcState *)user_data;
    const gchar *text = gtk_label_get_text(GTK_LABEL(state->label));
    state->primo = atoi(text);

    char op = (char)GPOINTER_TO_INT(g_object_get_data(G_OBJECT(widget), "operazione"));
    state->operazione = op;
    state->operazione_in_corso = TRUE;
}

// Callback "="
static void calculate_Result(GtkWidget *widget, gpointer user_data)
{
    CalcState *state = (CalcState *)user_data;
    const gchar *text = gtk_label_get_text(GTK_LABEL(state->label));
    state->secondo = atoi(text);

    int result = 0;
    switch (state->operazione)
    {
    case '+':
        result = state->primo + state->secondo;
        break;
    case '-':
        result = state->primo - state->secondo;
        break;
    case '*':
        result = state->primo * state->secondo;
        break;
    case '/':
        if (state->secondo != 0)
            result = state->primo / state->secondo;
        else
        {
            gtk_label_set_text(GTK_LABEL(state->label), "Errore");
            return;
        }
        break;
    default:
        return;
    }

    char buf[256];
    sprintf(buf, "%d", result);
    gtk_label_set_text(GTK_LABEL(state->label), buf);
    state->operazione_in_corso = TRUE;
}

// Callback "C"
static void clear_Display(GtkWidget *widget, gpointer user_data)
{
    CalcState *state = (CalcState *)user_data;
    gtk_label_set_text(GTK_LABEL(state->label), "");
    state->primo = 0;
    state->secondo = 0;
    state->operazione = 0;
    state->operazione_in_corso = FALSE;
}

static void activate(GtkApplication *app, gpointer user_data)
{
    GtkWidget *window, *box, *grid_nums, *grid_ops, *button, *label;
    CalcState *calc_state = g_new(CalcState, 1);
    calc_state->primo = 0;
    calc_state->secondo = 0;
    calc_state->operazione = 0;
    calc_state->operazione_in_corso = FALSE;

    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Calculator");
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 400);

    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_window_set_child(GTK_WINDOW(window), box);

    label = gtk_label_new("");
    gtk_box_append(GTK_BOX(box), label);
    calc_state->label = label;

    // Grid numeri
    grid_nums = gtk_grid_new();
    gtk_grid_set_row_homogeneous(GTK_GRID(grid_nums), TRUE);
    gtk_grid_set_column_homogeneous(GTK_GRID(grid_nums), TRUE);
    gtk_box_append(GTK_BOX(box), grid_nums);

    int count = 1;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            char buf[2];
            sprintf(buf, "%d", count);
            button = gtk_button_new_with_label(buf);
            g_object_set_data(G_OBJECT(button), "numero", GINT_TO_POINTER(count));
            g_signal_connect(button, "clicked", G_CALLBACK(manage_Number), calc_state);
            gtk_grid_attach(GTK_GRID(grid_nums), button, j, i, 1, 1);
            count++;
        }
    }

    // Pulsante 0
    button = gtk_button_new_with_label("0");
    g_object_set_data(G_OBJECT(button), "numero", GINT_TO_POINTER(0));
    g_signal_connect(button, "clicked", G_CALLBACK(manage_Number), calc_state);
    gtk_grid_attach(GTK_GRID(grid_nums), button, 1, 3, 1, 1);

    // Grid operazioni
    grid_ops = gtk_grid_new();
    gtk_grid_set_row_homogeneous(GTK_GRID(grid_ops), TRUE);
    gtk_grid_set_column_homogeneous(GTK_GRID(grid_ops), TRUE);
    gtk_box_append(GTK_BOX(box), grid_ops);

    char simboli[] = {'+', '-', '*', '/'};
    for (int i = 0; i < 4; i++)
    {
        char label_op[2] = {simboli[i], '\0'};
        button = gtk_button_new_with_label(label_op);
        g_object_set_data(G_OBJECT(button), "operazione", GINT_TO_POINTER(simboli[i]));
        g_signal_connect(button, "clicked", G_CALLBACK(manage_Operation), calc_state);
        gtk_grid_attach(GTK_GRID(grid_ops), button, i, 0, 1, 1);
    }

    // Pulsante "="
    button = gtk_button_new_with_label("=");
    g_signal_connect(button, "clicked", G_CALLBACK(calculate_Result), calc_state);
    gtk_grid_attach(GTK_GRID(grid_ops), button, 0, 1, 2, 1);

    // Pulsante "C"
    button = gtk_button_new_with_label("C");
    g_signal_connect(button, "clicked", G_CALLBACK(clear_Display), calc_state);
    gtk_grid_attach(GTK_GRID(grid_ops), button, 2, 1, 2, 1);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv)
{
    GtkApplication *app;
    int status;

    app = gtk_application_new("org.gtk.example", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}