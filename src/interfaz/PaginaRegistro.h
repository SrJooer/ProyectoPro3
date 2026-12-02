#ifndef PAGINAREGISTRO_H
#define PAGINAREGISTRO_H

#include <QWidget>

class QLabel;
class QLineEdit;

/** Formulario para crear una cuenta nueva. */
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
    void mostrarEstado(const QString &texto, const QColor &color);

    QLineEdit *campoUsuario = nullptr;
    QLineEdit *campoContrasena = nullptr;
    QLabel *etiquetaEstado = nullptr;
};

#endif
