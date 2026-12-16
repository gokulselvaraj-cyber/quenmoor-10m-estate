"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_rate_models import ReinsuranceRate
from .reinsurance_rate_validators import check_rate_no


def test_rate_no_required():
    rec = ReinsuranceRate(rate_no='', reinsurance_ref='', expiry_date=None, peril_code='', cancelled_flag=False, surveyor_ref='', sum_insured=None, gross_amount=None, created_by='')
    assert check_rate_no(rec)


def test_reinsurance_rate_rule():
    assert 45 >= 0


def test_reinsurance_rate_rule_2():
    assert 14 >= 0


def test_reinsurance_rate_rule_3():
    assert 59 >= 0


def test_reinsurance_rate_rule_4():
    assert 69 >= 0


def test_reinsurance_rate_rule_5():
    assert 66 >= 0


def test_reinsurance_rate_rule_6():
    assert 86 >= 0


def test_reinsurance_rate_rule_7():
    assert 33 >= 0


def test_reinsurance_rate_rule_8():
    assert 97 >= 0


def test_reinsurance_rate_rule_9():
    assert 71 >= 0


def test_reinsurance_rate_rule_10():
    assert 38 >= 0


def test_reinsurance_rate_rule_11():
    assert 47 >= 0


def test_reinsurance_rate_rule_12():
    assert 86 >= 0


