#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "BST.h"
#include <QGraphicsScene>
#include <QTimer>
#include <vector>
#include <QString>
#include <QPointF>
#include <QMap>
#include <QLabel>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_insertButton_clicked();

    void on_searchButton_clicked();

    void on_deleteButton_clicked();

    void on_clearButton_clicked();

    void on_postorderButton_clicked();

    void on_inorderButton_clicked();

    void on_preorderButton_clicked();

private:
    Ui::MainWindow *ui;
    BST tree;
    QGraphicsScene* scene;
    void drawTree();
    void drawNode(Node* p);
    bool searching = false;
    int searchValue = 0;
    void setupStyle();
    void setupLayout();
    QMap<Node*, QPointF> positions;

    void calculatePositions(Node* p, int level, int& index);

    QTimer* timer;

    vector<int> traversalValues;
    int currentIndex = 0;

    bool traversing = false;
    QString traversalOutput;

    void startTraversal(vector<int> values);
    void animateTraversal();
    QLabel* nodesLabel;
    QLabel* heightLabel;
    QLabel* leavesLabel;
    QLabel* balanceLabel;
    QPushButton* minButton;
    QPushButton* maxButton;
    QPushButton* zoomInButton;
    QPushButton* zoomOutButton;
    QPushButton* fitButton;
    QPushButton* saveButton;
    QPushButton* loadButton;

    void saveCurrentTree();
    void loadCurrentTree();

    void zoomIn();
    void zoomOut();
    void fitTree();

    void showMinimum();
    void showMaximum();
    QPushButton* levelOrderButton;

    void updateStatistics();
    QPushButton* randomButton;
    QPushButton* balanceButton;
    void balanceCurrentTree();

    void generateRandom();
};
#endif // MAINWINDOW_H
