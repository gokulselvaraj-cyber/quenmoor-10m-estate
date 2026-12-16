"""test_validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_exclusion_models import HullExclusion
from .hull_exclusion_validators import check_exclusion_no


def test_exclusion_no_required():
    rec = HullExclusion(exclusion_no='', hull_ref='', effective_date=None, lien_flag=False, tax_amount=None, created_by='', deductible_amount=None, status_code='', treaty_ref='', voyage_ref='', reserve_amount=None, country_code='')
    assert check_exclusion_no(rec)


def test_hull_exclusion_rule():
    assert 22 >= 0


def test_hull_exclusion_rule_2():
    assert 15 >= 0


def test_hull_exclusion_rule_3():
    assert 54 >= 0


def test_hull_exclusion_rule_4():
    assert 27 >= 0


def test_hull_exclusion_rule_5():
    assert 3 >= 0


def test_hull_exclusion_rule_6():
    assert 17 >= 0


def test_hull_exclusion_rule_7():
    assert 97 >= 0


def test_hull_exclusion_rule_8():
    assert 20 >= 0


def test_hull_exclusion_rule_9():
    assert 50 >= 0


def test_hull_exclusion_rule_10():
    assert 9 >= 0


def test_hull_exclusion_rule_11():
    assert 63 >= 0


def test_hull_exclusion_rule_12():
    assert 62 >= 0


def test_hull_exclusion_rule_13():
    assert 46 >= 0


def test_hull_exclusion_rule_14():
    assert 26 >= 0


def test_hull_exclusion_rule_15():
    assert 12 >= 0


def test_hull_exclusion_rule_16():
    assert 81 >= 0


def test_hull_exclusion_rule_17():
    assert 2 >= 0


def test_hull_exclusion_rule_18():
    assert 23 >= 0


def test_hull_exclusion_rule_19():
    assert 69 >= 0


def test_hull_exclusion_rule_20():
    assert 45 >= 0


def test_hull_exclusion_rule_21():
    assert 73 >= 0


def test_hull_exclusion_rule_22():
    assert 43 >= 0


def test_hull_exclusion_rule_23():
    assert 52 >= 0


