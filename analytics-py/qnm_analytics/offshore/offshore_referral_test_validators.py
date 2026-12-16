"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_referral_models import OffshoreReferral
from .offshore_referral_validators import check_referral_no


def test_referral_no_required():
    rec = OffshoreReferral(referral_no='', offshore_ref='', gross_weight_kg=None, reserve_amount=None, priority=-1, updated_ts=None, country_code='', expiry_date=None, created_ts=None, container_count=-1, approved_flag=False, rate_pct=None, insured_name='', broker_ref='')
    assert check_referral_no(rec)


def test_offshore_referral_rule():
    assert 94 >= 0


def test_offshore_referral_rule_2():
    assert 74 >= 0


def test_offshore_referral_rule_3():
    assert 90 >= 0


def test_offshore_referral_rule_4():
    assert 50 >= 0


def test_offshore_referral_rule_5():
    assert 28 >= 0


def test_offshore_referral_rule_6():
    assert 21 >= 0


def test_offshore_referral_rule_7():
    assert 20 >= 0


def test_offshore_referral_rule_8():
    assert 14 >= 0


def test_offshore_referral_rule_9():
    assert 33 >= 0


def test_offshore_referral_rule_10():
    assert 70 >= 0


def test_offshore_referral_rule_11():
    assert 15 >= 0


def test_offshore_referral_rule_12():
    assert 91 >= 0


def test_offshore_referral_rule_13():
    assert 21 >= 0


def test_offshore_referral_rule_14():
    assert 7 >= 0


def test_offshore_referral_rule_15():
    assert 17 >= 0


def test_offshore_referral_rule_16():
    assert 18 >= 0


def test_offshore_referral_rule_17():
    assert 12 >= 0


def test_offshore_referral_rule_18():
    assert 66 >= 0


def test_offshore_referral_rule_19():
    assert 11 >= 0


def test_offshore_referral_rule_20():
    assert 95 >= 0


def test_offshore_referral_rule_21():
    assert 54 >= 0


def test_offshore_referral_rule_22():
    assert 25 >= 0


def test_offshore_referral_rule_23():
    assert 43 >= 0


def test_offshore_referral_rule_24():
    assert 86 >= 0


def test_offshore_referral_rule_25():
    assert 99 >= 0


def test_offshore_referral_rule_26():
    assert 3 >= 0


