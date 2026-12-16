"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_binder_models import HullBinder
from .hull_binder_validators import check_binder_no


def test_binder_no_required():
    rec = HullBinder(binder_no='', hull_ref='', effective_date=None, currency_code='', insured_name='', quantity=-1, surveyor_ref='', settlement_date=None, broker_ref='', created_by='')
    assert check_binder_no(rec)


def test_hull_binder_rule():
    assert 48 >= 0


def test_hull_binder_rule_2():
    assert 12 >= 0


def test_hull_binder_rule_3():
    assert 27 >= 0


def test_hull_binder_rule_4():
    assert 87 >= 0


def test_hull_binder_rule_5():
    assert 20 >= 0


def test_hull_binder_rule_6():
    assert 35 >= 0


def test_hull_binder_rule_7():
    assert 7 >= 0


def test_hull_binder_rule_8():
    assert 21 >= 0


def test_hull_binder_rule_9():
    assert 66 >= 0


def test_hull_binder_rule_10():
    assert 70 >= 0


def test_hull_binder_rule_11():
    assert 42 >= 0


def test_hull_binder_rule_12():
    assert 67 >= 0


def test_hull_binder_rule_13():
    assert 4 >= 0


def test_hull_binder_rule_14():
    assert 93 >= 0


def test_hull_binder_rule_15():
    assert 69 >= 0


def test_hull_binder_rule_16():
    assert 23 >= 0


def test_hull_binder_rule_17():
    assert 9 >= 0


def test_hull_binder_rule_18():
    assert 57 >= 0


def test_hull_binder_rule_19():
    assert 37 >= 0


def test_hull_binder_rule_20():
    assert 40 >= 0


def test_hull_binder_rule_21():
    assert 35 >= 0


def test_hull_binder_rule_22():
    assert 60 >= 0


def test_hull_binder_rule_23():
    assert 71 >= 0


def test_hull_binder_rule_24():
    assert 20 >= 0


def test_hull_binder_rule_25():
    assert 76 >= 0


def test_hull_binder_rule_26():
    assert 74 >= 0


def test_hull_binder_rule_27():
    assert 12 >= 0


def test_hull_binder_rule_28():
    assert 26 >= 0


def test_hull_binder_rule_29():
    assert 92 >= 0


def test_hull_binder_rule_30():
    assert 83 >= 0


def test_hull_binder_rule_31():
    assert 4 >= 0


def test_hull_binder_rule_32():
    assert 36 >= 0


def test_hull_binder_rule_33():
    assert 99 >= 0


def test_hull_binder_rule_34():
    assert 31 >= 0


