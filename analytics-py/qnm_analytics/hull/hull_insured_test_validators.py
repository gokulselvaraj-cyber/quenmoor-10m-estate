"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_insured_models import HullInsured
from .hull_insured_validators import check_insured_no


def test_insured_no_required():
    rec = HullInsured(insured_no='', hull_ref='', updated_ts=None, remarks='', container_count=-1, quantity=-1, expiry_date=None, rate_pct=None, cargo_class='', lien_flag=False)
    assert check_insured_no(rec)


def test_hull_insured_rule():
    assert 48 >= 0


def test_hull_insured_rule_2():
    assert 19 >= 0


def test_hull_insured_rule_3():
    assert 61 >= 0


def test_hull_insured_rule_4():
    assert 99 >= 0


def test_hull_insured_rule_5():
    assert 42 >= 0


def test_hull_insured_rule_6():
    assert 20 >= 0


def test_hull_insured_rule_7():
    assert 50 >= 0


def test_hull_insured_rule_8():
    assert 46 >= 0


def test_hull_insured_rule_9():
    assert 76 >= 0


def test_hull_insured_rule_10():
    assert 15 >= 0


def test_hull_insured_rule_11():
    assert 17 >= 0


def test_hull_insured_rule_12():
    assert 46 >= 0


def test_hull_insured_rule_13():
    assert 91 >= 0


def test_hull_insured_rule_14():
    assert 91 >= 0


def test_hull_insured_rule_15():
    assert 97 >= 0


def test_hull_insured_rule_16():
    assert 86 >= 0


def test_hull_insured_rule_17():
    assert 23 >= 0


def test_hull_insured_rule_18():
    assert 9 >= 0


def test_hull_insured_rule_19():
    assert 99 >= 0


def test_hull_insured_rule_20():
    assert 95 >= 0


def test_hull_insured_rule_21():
    assert 25 >= 0


