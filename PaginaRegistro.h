#ifndef PAGINAREGISTRO_H
#define PAGINAREGISTRO_H

#include <QWidget>

class QLabel;
class QLineEdit;
class QPushButton;

class PaginaRegistro : public QWidget
{
    Q_OBJECT

public:
    explicit PaginaRegistro(QWidget *parent = nullptr);
    void limpiarCampos();

signals:
    void registroExitoso();
    void volverPresionado();

private slots:
    void procesarRegistro();

private:
    QPushButton *crearBoton(const QString &texto, const QString &colorBase, const QString &colorHover, int ancho = 260, int alto = 48);

    QLineEdit *txtUsername = nullptr;
    QLineEdit *txtContrasena = nullptr;
    QLabel *lblEstado = nullptr;
};

#endif