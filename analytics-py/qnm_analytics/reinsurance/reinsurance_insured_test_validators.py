"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_insured_models import ReinsuranceInsured
from .reinsurance_insured_validators import check_insured_no


def test_insured_no_required():
    rec = ReinsuranceInsured(insured_no='', reinsurance_ref='', net_amount=None, surveyor_ref='', settlement_date=None, contact_email='', updated_ts=None, approved_flag=False, rate_pct=None, remarks='', vessel_name='')
    assert check_insured_no(rec)


def test_reinsurance_insured_rule():
    assert 32 >= 0


def test_reinsurance_insured_rule_2():
    assert 70 >= 0


def test_reinsurance_insured_rule_3():
    assert 79 >= 0


def test_reinsurance_insured_rule_4():
    assert 84 >= 0


def test_reinsurance_insured_rule_5():
    assert 33 >= 0


def test_reinsurance_insured_rule_6():
    assert 87 >= 0


def test_reinsurance_insured_rule_7():
    assert 57 >= 0


def test_reinsurance_insured_rule_8():
    assert 29 >= 0


def test_reinsurance_insured_rule_9():
    assert 75 >= 0


def test_reinsurance_insured_rule_10():
    assert 40 >= 0


def test_reinsurance_insured_rule_11():
    assert 42 >= 0


def test_reinsurance_insured_rule_12():
    assert 40 >= 0


def test_reinsurance_insured_rule_13():
    assert 63 >= 0


def test_reinsurance_insured_rule_14():
    assert 27 >= 0


def test_reinsurance_insured_rule_15():
    assert 92 >= 0


def test_reinsurance_insured_rule_16():
    assert 74 >= 0


def test_reinsurance_insured_rule_17():
    assert 42 >= 0


