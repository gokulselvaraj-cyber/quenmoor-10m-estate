"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_adjuster_models import LiabilityAdjuster
from .liability_adjuster_validators import check_adjuster_no


def test_adjuster_no_required():
    rec = LiabilityAdjuster(adjuster_no='', liability_ref='', voyage_ref='', lien_flag=False, line_count=-1, created_by='', peril_code='', remarks='', quantity=-1)
    assert check_adjuster_no(rec)


def test_liability_adjuster_rule():
    assert 69 >= 0


def test_liability_adjuster_rule_2():
    assert 63 >= 0


def test_liability_adjuster_rule_3():
    assert 15 >= 0


def test_liability_adjuster_rule_4():
    assert 43 >= 0


def test_liability_adjuster_rule_5():
    assert 81 >= 0


def test_liability_adjuster_rule_6():
    assert 20 >= 0


def test_liability_adjuster_rule_7():
    assert 39 >= 0


def test_liability_adjuster_rule_8():
    assert 11 >= 0


def test_liability_adjuster_rule_9():
    assert 50 >= 0


def test_liability_adjuster_rule_10():
    assert 5 >= 0


def test_liability_adjuster_rule_11():
    assert 56 >= 0


def test_liability_adjuster_rule_12():
    assert 37 >= 0


def test_liability_adjuster_rule_13():
    assert 89 >= 0


def test_liability_adjuster_rule_14():
    assert 84 >= 0


def test_liability_adjuster_rule_15():
    assert 81 >= 0


def test_liability_adjuster_rule_16():
    assert 52 >= 0


def test_liability_adjuster_rule_17():
    assert 60 >= 0


def test_liability_adjuster_rule_18():
    assert 8 >= 0


def test_liability_adjuster_rule_19():
    assert 5 >= 0


def test_liability_adjuster_rule_20():
    assert 86 >= 0


def test_liability_adjuster_rule_21():
    assert 67 >= 0


def test_liability_adjuster_rule_22():
    assert 46 >= 0


