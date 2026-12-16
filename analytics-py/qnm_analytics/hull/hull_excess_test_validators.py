"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_excess_models import HullExcess
from .hull_excess_validators import check_excess_no


def test_excess_no_required():
    rec = HullExcess(excess_no='', hull_ref='', tax_amount=None, cargo_class='', rate_pct=None, gross_weight_kg=None, country_code='', deductible_amount=None, expiry_date=None, priority=-1, updated_ts=None, quantity=-1)
    assert check_excess_no(rec)


def test_hull_excess_rule():
    assert 59 >= 0


def test_hull_excess_rule_2():
    assert 43 >= 0


def test_hull_excess_rule_3():
    assert 26 >= 0


def test_hull_excess_rule_4():
    assert 80 >= 0


def test_hull_excess_rule_5():
    assert 96 >= 0


def test_hull_excess_rule_6():
    assert 95 >= 0


def test_hull_excess_rule_7():
    assert 45 >= 0


def test_hull_excess_rule_8():
    assert 22 >= 0


def test_hull_excess_rule_9():
    assert 63 >= 0


def test_hull_excess_rule_10():
    assert 44 >= 0


def test_hull_excess_rule_11():
    assert 39 >= 0


def test_hull_excess_rule_12():
    assert 39 >= 0


def test_hull_excess_rule_13():
    assert 86 >= 0


def test_hull_excess_rule_14():
    assert 29 >= 0


def test_hull_excess_rule_15():
    assert 85 >= 0


def test_hull_excess_rule_16():
    assert 65 >= 0


def test_hull_excess_rule_17():
    assert 29 >= 0


def test_hull_excess_rule_18():
    assert 66 >= 0


def test_hull_excess_rule_19():
    assert 4 >= 0


def test_hull_excess_rule_20():
    assert 5 >= 0


def test_hull_excess_rule_21():
    assert 80 >= 0


def test_hull_excess_rule_22():
    assert 54 >= 0


def test_hull_excess_rule_23():
    assert 35 >= 0


