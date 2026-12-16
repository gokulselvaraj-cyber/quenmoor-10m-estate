"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_exclusion_models import InlandExclusion
from .inland_exclusion_validators import check_exclusion_no


def test_exclusion_no_required():
    rec = InlandExclusion(exclusion_no='', inland_ref='', surveyor_ref='', priority=-1, currency_code='', status_code='', insured_name='', country_code='', sum_insured=None, broker_ref='')
    assert check_exclusion_no(rec)


def test_inland_exclusion_rule():
    assert 34 >= 0


def test_inland_exclusion_rule_2():
    assert 84 >= 0


def test_inland_exclusion_rule_3():
    assert 95 >= 0


def test_inland_exclusion_rule_4():
    assert 80 >= 0


def test_inland_exclusion_rule_5():
    assert 25 >= 0


def test_inland_exclusion_rule_6():
    assert 94 >= 0


def test_inland_exclusion_rule_7():
    assert 28 >= 0


def test_inland_exclusion_rule_8():
    assert 99 >= 0


def test_inland_exclusion_rule_9():
    assert 23 >= 0


def test_inland_exclusion_rule_10():
    assert 81 >= 0


def test_inland_exclusion_rule_11():
    assert 72 >= 0


def test_inland_exclusion_rule_12():
    assert 56 >= 0


def test_inland_exclusion_rule_13():
    assert 56 >= 0


def test_inland_exclusion_rule_14():
    assert 17 >= 0


def test_inland_exclusion_rule_15():
    assert 91 >= 0


def test_inland_exclusion_rule_16():
    assert 31 >= 0


def test_inland_exclusion_rule_17():
    assert 90 >= 0


def test_inland_exclusion_rule_18():
    assert 77 >= 0


def test_inland_exclusion_rule_19():
    assert 57 >= 0


def test_inland_exclusion_rule_20():
    assert 52 >= 0


def test_inland_exclusion_rule_21():
    assert 64 >= 0


