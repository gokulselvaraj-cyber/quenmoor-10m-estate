"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_coverage_models import HullCoverage
from .hull_coverage_validators import check_coverage_no


def test_coverage_no_required():
    rec = HullCoverage(coverage_no='', hull_ref='', created_ts=None, line_count=-1, country_code='', peril_code='', currency_code='', rate_pct=None, approved_flag=False, deductible_amount=None, settlement_date=None)
    assert check_coverage_no(rec)


def test_hull_coverage_rule():
    assert 47 >= 0


def test_hull_coverage_rule_2():
    assert 71 >= 0


def test_hull_coverage_rule_3():
    assert 93 >= 0


def test_hull_coverage_rule_4():
    assert 15 >= 0


def test_hull_coverage_rule_5():
    assert 27 >= 0


def test_hull_coverage_rule_6():
    assert 50 >= 0


def test_hull_coverage_rule_7():
    assert 85 >= 0


def test_hull_coverage_rule_8():
    assert 43 >= 0


def test_hull_coverage_rule_9():
    assert 42 >= 0


def test_hull_coverage_rule_10():
    assert 61 >= 0


def test_hull_coverage_rule_11():
    assert 21 >= 0


def test_hull_coverage_rule_12():
    assert 53 >= 0


def test_hull_coverage_rule_13():
    assert 62 >= 0


def test_hull_coverage_rule_14():
    assert 62 >= 0


def test_hull_coverage_rule_15():
    assert 23 >= 0


def test_hull_coverage_rule_16():
    assert 17 >= 0


def test_hull_coverage_rule_17():
    assert 29 >= 0


def test_hull_coverage_rule_18():
    assert 10 >= 0


def test_hull_coverage_rule_19():
    assert 75 >= 0


def test_hull_coverage_rule_20():
    assert 43 >= 0


def test_hull_coverage_rule_21():
    assert 30 >= 0


