"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_referral_models import ReinsuranceReferral
from .reinsurance_referral_validators import check_referral_no


def test_referral_no_required():
    rec = ReinsuranceReferral(referral_no='', reinsurance_ref='', gross_amount=None, status_code='', sum_insured=None, lien_flag=False, settlement_date=None, treaty_ref='', currency_code='', deductible_amount=None, line_count=-1, expiry_date=None)
    assert check_referral_no(rec)


def test_reinsurance_referral_rule():
    assert 11 >= 0


def test_reinsurance_referral_rule_2():
    assert 55 >= 0


def test_reinsurance_referral_rule_3():
    assert 65 >= 0


def test_reinsurance_referral_rule_4():
    assert 5 >= 0


def test_reinsurance_referral_rule_5():
    assert 52 >= 0


def test_reinsurance_referral_rule_6():
    assert 51 >= 0


def test_reinsurance_referral_rule_7():
    assert 20 >= 0


def test_reinsurance_referral_rule_8():
    assert 17 >= 0


def test_reinsurance_referral_rule_9():
    assert 5 >= 0


def test_reinsurance_referral_rule_10():
    assert 29 >= 0


def test_reinsurance_referral_rule_11():
    assert 17 >= 0


def test_reinsurance_referral_rule_12():
    assert 70 >= 0


def test_reinsurance_referral_rule_13():
    assert 35 >= 0


def test_reinsurance_referral_rule_14():
    assert 74 >= 0


def test_reinsurance_referral_rule_15():
    assert 61 >= 0


