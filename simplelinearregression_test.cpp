// Tests all classes and dialogs, used to measure the code coverage
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include <QApplication>
#include <QDoubleSpinBox>
#include <QKeyEvent>
#include <QPushButton>
#include <QSpinBox>
#include <QTimer>

#include "qttestsimplelinearregressionmaindialog.h"
#include "qttestsimplelinearregressionmenudialog.h"
#include "simplelinearregressionmenudialog.h"

namespace {

int n_errors = 0;

void check(const bool condition, const std::string& description)
{
  if (!condition)
  {
    std::cerr << "Test failed: " << description << '\n';
    ++n_errors;
  }
}

void test_menu_dialog()
{
  ribi::ToolTestSimpleLinearRegressionMenuDialog d;
  for (const std::string arg: {"--about", "--help", "--history", "--licence", "--version"})
  {
    check(d.Execute( {"SimpleLinearRegression", arg} ) == 0, "Command-line argument " + arg);
  }
  check(d.Execute( {"SimpleLinearRegression"} ) == 0, "Without arguments, show the help");
  check(d.Execute( {"SimpleLinearRegression", "-x"} ) == 1, "Unknown argument");
}

/// Close every modal dialog regularly, so that a modal dialog does not block the test
void close_modal_dialogs_regularly()
{
  QTimer * const timer = new QTimer(qApp);
  QObject::connect(timer, &QTimer::timeout, []()
    {
      if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); }
    }
  );
  timer->start(100);
}

void press_key(QWidget& w, const Qt::Key key)
{
  QKeyEvent e(QEvent::KeyPress, key, Qt::NoModifier);
  QApplication::sendEvent(&w, &e);
}

void test_qt_main_dialog()
{
  ribi::QtToolTestSimpleLinearRegressionMainDialog d;
  // The dialog starts with four points on two lines, y = x/2 and y = -x/2
  d.findChild<QSpinBox*>("box_int_x")->setValue(1);
  d.findChild<QDoubleSpinBox*>("box_double_y")->setValue(-100.0);
  d.findChild<QPushButton*>("button")->click();
  check(d.windowTitle().startsWith("y = "), "Show the equation of the trendline");
  check(!d.windowTitle().contains("+"), "A negative intercept is shown without a plus");
}

void test_qt_menu_dialog()
{
  ribi::QtToolTestSimpleLinearRegressionMenuDialog d;
  d.show();
  d.findChild<QPushButton*>("button_about")->click();
  d.findChild<QPushButton*>("button_start")->click();
  press_key(d, Qt::Key_A);
  check(d.isVisible(), "Another key does not close the menu");
  press_key(d, Qt::Key_Escape);
  check(!d.isVisible(), "Escape closes the menu");
  d.show();
  d.findChild<QPushButton*>("button_quit")->click();
  check(!d.isVisible(), "Quit closes the menu");
}

} //~namespace

int main(int argc, char * argv[])
{
  test_menu_dialog();

  QApplication app(argc, argv);
  close_modal_dialogs_regularly();
  test_qt_main_dialog();
  test_qt_menu_dialog();

  if (n_errors != 0)
  {
    std::cerr << n_errors << " test(s) failed\n";
    return EXIT_FAILURE;
  }
  std::cout << "All tests passed\n";
  return EXIT_SUCCESS;
}
