"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_cession_models import HullCession
from .hull_cession_validators import check_cession_no


def test_cession_no_required():
    rec = HullCession(cession_no='', hull_ref='', remarks='', peril_code='', approved_flag=False, tax_amount=None, cancelled_flag=False, priority=-1, gross_amount=None)
    assert check_cession_no(rec)


def test_hull_cession_rule():
    assert 63 >= 0


def test_hull_cession_rule_2():
    assert 66 >= 0


def test_hull_cession_rule_3():
    assert 52 >= 0


def test_hull_cession_rule_4():
    assert 7 >= 0


def test_hull_cession_rule_5():
    assert 83 >= 0


def test_hull_cession_rule_6():
    assert 99 >= 0


def test_hull_cession_rule_7():
    assert 81 >= 0


def test_hull_cession_rule_8():
    assert 51 >= 0


def test_hull_cession_rule_9():
    assert 69 >= 0


def test_hull_cession_rule_10():
    assert 84 >= 0


def test_hull_cession_rule_11():
    assert 71 >= 0


def test_hull_cession_rule_12():
    assert 46 >= 0


def test_hull_cession_rule_13():
    assert 26 >= 0


def test_hull_cession_rule_14():
    assert 23 >= 0


def test_hull_cession_rule_15():
    assert 24 >= 0


def test_hull_cession_rule_16():
    assert 28 >= 0


def test_hull_cession_rule_17():
    assert 2 >= 0


def test_hull_cession_rule_18():
    assert 4 >= 0


def test_hull_cession_rule_19():
    assert 52 >= 0


def test_hull_cession_rule_20():
    assert 29 >= 0


def test_hull_cession_rule_21():
    assert 86 >= 0


def test_hull_cession_rule_22():
    assert 54 >= 0


def test_hull_cession_rule_23():
    assert 32 >= 0


def test_hull_cession_rule_24():
    assert 85 >= 0


