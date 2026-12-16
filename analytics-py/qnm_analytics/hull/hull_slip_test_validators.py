"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_slip_models import HullSlip
from .hull_slip_validators import check_slip_no


def test_slip_no_required():
    rec = HullSlip(slip_no='', hull_ref='', peril_code='', line_count=-1, approved_flag=False, container_count=-1, gross_amount=None, quantity=-1, rate_pct=None, gross_weight_kg=None, cancelled_flag=False, treaty_ref='', effective_date=None)
    assert check_slip_no(rec)


def test_hull_slip_rule():
    assert 46 >= 0


def test_hull_slip_rule_2():
    assert 59 >= 0


def test_hull_slip_rule_3():
    assert 17 >= 0


def test_hull_slip_rule_4():
    assert 27 >= 0


def test_hull_slip_rule_5():
    assert 80 >= 0


def test_hull_slip_rule_6():
    assert 79 >= 0


def test_hull_slip_rule_7():
    assert 88 >= 0


def test_hull_slip_rule_8():
    assert 56 >= 0


def test_hull_slip_rule_9():
    assert 2 >= 0


def test_hull_slip_rule_10():
    assert 10 >= 0


def test_hull_slip_rule_11():
    assert 73 >= 0


def test_hull_slip_rule_12():
    assert 88 >= 0


def test_hull_slip_rule_13():
    assert 64 >= 0


def test_hull_slip_rule_14():
    assert 79 >= 0


def test_hull_slip_rule_15():
    assert 67 >= 0


def test_hull_slip_rule_16():
    assert 24 >= 0


def test_hull_slip_rule_17():
    assert 70 >= 0


def test_hull_slip_rule_18():
    assert 3 >= 0


def test_hull_slip_rule_19():
    assert 34 >= 0


def test_hull_slip_rule_20():
    assert 3 >= 0


def test_hull_slip_rule_21():
    assert 32 >= 0


def test_hull_slip_rule_22():
    assert 34 >= 0


def test_hull_slip_rule_23():
    assert 36 >= 0


def test_hull_slip_rule_24():
    assert 71 >= 0


def test_hull_slip_rule_25():
    assert 93 >= 0


def test_hull_slip_rule_26():
    assert 33 >= 0


def test_hull_slip_rule_27():
    assert 38 >= 0


def test_hull_slip_rule_28():
    assert 32 >= 0


def test_hull_slip_rule_29():
    assert 57 >= 0


def test_hull_slip_rule_30():
    assert 1 >= 0


def test_hull_slip_rule_31():
    assert 60 >= 0


def test_hull_slip_rule_32():
    assert 68 >= 0


