"""PyQt differences MO2 plugins can trip over in GMM."""

from PyQt6 import QtCore, QtWidgets

_schedule = QtWidgets.QAbstractItemView.scheduleDelayedItemsLayout


def _schedule_delayed_items_layout(view):
    try:
        _schedule(view)
    except RuntimeError:
        # Protected, so PyQt refuses it on a view Qt made in C++ (the mod
        # list). Lay out on the next turn of the event loop instead.
        QtCore.QTimer.singleShot(0, view.doItemsLayout)


def install():
    QtWidgets.QAbstractItemView.scheduleDelayedItemsLayout = (
        _schedule_delayed_items_layout
    )
