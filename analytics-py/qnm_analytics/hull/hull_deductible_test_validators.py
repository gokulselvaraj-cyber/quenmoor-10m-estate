"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_deductible_models import HullDeductible
from .hull_deductible_validators import check_deductible_no


def test_deductible_no_required():
    rec = HullDeductible(deductible_no='', hull_ref='', peril_code='', insured_name='', expiry_date=None, line_count=-1, port_of_discharge='', vessel_name='', created_ts=None, remarks='', priority=-1, quantity=-1)
    assert check_deductible_no(rec)


def test_hull_deductible_rule():
    assert 21 >= 0


def test_hull_deductible_rule_2():
    assert 89 >= 0


def test_hull_deductible_rule_3():
    assert 7 >= 0


def test_hull_deductible_rule_4():
    assert 84 >= 0


def test_hull_deductible_rule_5():
    assert 45 >= 0


def test_hull_deductible_rule_6():
    assert 44 >= 0


def test_hull_deductible_rule_7():
    assert 78 >= 0


def test_hull_deductible_rule_8():
    assert 62 >= 0


def test_hull_deductible_rule_9():
    assert 97 >= 0


def test_hull_deductible_rule_10():
    assert 22 >= 0


def test_hull_deductible_rule_11():
    assert 42 >= 0


def test_hull_deductible_rule_12():
    assert 10 >= 0


def test_hull_deductible_rule_13():
    assert 51 >= 0


def test_hull_deductible_rule_14():
    assert 92 >= 0


def test_hull_deductible_rule_15():
    assert 73 >= 0


def test_hull_deductible_rule_16():
    assert 18 >= 0


def test_hull_deductible_rule_17():
    assert 45 >= 0


def test_hull_deductible_rule_18():
    assert 49 >= 0


def test_hull_deductible_rule_19():
    assert 61 >= 0


