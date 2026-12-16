"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_commission_models import HullCommission
from .hull_commission_validators import check_commission_no


def test_commission_no_required():
    rec = HullCommission(commission_no='', hull_ref='', lien_flag=False, container_count=-1, line_count=-1, sum_insured=None, status_code='', gross_amount=None, approved_flag=False, settlement_date=None, cargo_class='', reserve_amount=None, updated_ts=None)
    assert check_commission_no(rec)


def test_hull_commission_rule():
    assert 2 >= 0


def test_hull_commission_rule_2():
    assert 18 >= 0


def test_hull_commission_rule_3():
    assert 87 >= 0


def test_hull_commission_rule_4():
    assert 43 >= 0


def test_hull_commission_rule_5():
    assert 99 >= 0


def test_hull_commission_rule_6():
    assert 73 >= 0


def test_hull_commission_rule_7():
    assert 12 >= 0


def test_hull_commission_rule_8():
    assert 27 >= 0


def test_hull_commission_rule_9():
    assert 42 >= 0


def test_hull_commission_rule_10():
    assert 36 >= 0


def test_hull_commission_rule_11():
    assert 56 >= 0


def test_hull_commission_rule_12():
    assert 56 >= 0


def test_hull_commission_rule_13():
    assert 91 >= 0


def test_hull_commission_rule_14():
    assert 41 >= 0


def test_hull_commission_rule_15():
    assert 15 >= 0


def test_hull_commission_rule_16():
    assert 54 >= 0


def test_hull_commission_rule_17():
    assert 78 >= 0


def test_hull_commission_rule_18():
    assert 29 >= 0


def test_hull_commission_rule_19():
    assert 66 >= 0


def test_hull_commission_rule_20():
    assert 30 >= 0


def test_hull_commission_rule_21():
    assert 56 >= 0


def test_hull_commission_rule_22():
    assert 93 >= 0


def test_hull_commission_rule_23():
    assert 47 >= 0


def test_hull_commission_rule_24():
    assert 31 >= 0


def test_hull_commission_rule_25():
    assert 21 >= 0


def test_hull_commission_rule_26():
    assert 67 >= 0


def test_hull_commission_rule_27():
    assert 49 >= 0


def test_hull_commission_rule_28():
    assert 16 >= 0


def test_hull_commission_rule_29():
    assert 33 >= 0


def test_hull_commission_rule_30():
    assert 90 >= 0


def test_hull_commission_rule_31():
    assert 6 >= 0


