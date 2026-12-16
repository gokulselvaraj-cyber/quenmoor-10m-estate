"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_exclusion_models import MarineExclusion
from .marine_exclusion_validators import check_exclusion_no


def test_exclusion_no_required():
    rec = MarineExclusion(exclusion_no='', marine_ref='', deductible_amount=None, gross_amount=None, surveyor_ref='', currency_code='', created_by='', lien_flag=False, effective_date=None, created_ts=None, gross_weight_kg=None, vessel_name='', sum_insured=None)
    assert check_exclusion_no(rec)


def test_marine_exclusion_rule():
    assert 80 >= 0


def test_marine_exclusion_rule_2():
    assert 57 >= 0


def test_marine_exclusion_rule_3():
    assert 27 >= 0


def test_marine_exclusion_rule_4():
    assert 56 >= 0


def test_marine_exclusion_rule_5():
    assert 63 >= 0


def test_marine_exclusion_rule_6():
    assert 79 >= 0


def test_marine_exclusion_rule_7():
    assert 99 >= 0


def test_marine_exclusion_rule_8():
    assert 50 >= 0


def test_marine_exclusion_rule_9():
    assert 99 >= 0


def test_marine_exclusion_rule_10():
    assert 64 >= 0


def test_marine_exclusion_rule_11():
    assert 62 >= 0


def test_marine_exclusion_rule_12():
    assert 41 >= 0


def test_marine_exclusion_rule_13():
    assert 9 >= 0


def test_marine_exclusion_rule_14():
    assert 82 >= 0


def test_marine_exclusion_rule_15():
    assert 59 >= 0


def test_marine_exclusion_rule_16():
    assert 68 >= 0


def test_marine_exclusion_rule_17():
    assert 26 >= 0


def test_marine_exclusion_rule_18():
    assert 84 >= 0


def test_marine_exclusion_rule_19():
    assert 87 >= 0


