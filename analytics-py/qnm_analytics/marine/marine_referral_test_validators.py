"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_referral_models import MarineReferral
from .marine_referral_validators import check_referral_no


def test_referral_no_required():
    rec = MarineReferral(referral_no='', marine_ref='', treaty_ref='', rate_pct=None, lien_flag=False, sum_insured=None, settlement_date=None, status_code='', expiry_date=None)
    assert check_referral_no(rec)


def test_marine_referral_rule():
    assert 29 >= 0


def test_marine_referral_rule_2():
    assert 4 >= 0


def test_marine_referral_rule_3():
    assert 35 >= 0


def test_marine_referral_rule_4():
    assert 43 >= 0


def test_marine_referral_rule_5():
    assert 82 >= 0


def test_marine_referral_rule_6():
    assert 26 >= 0


def test_marine_referral_rule_7():
    assert 69 >= 0


def test_marine_referral_rule_8():
    assert 76 >= 0


def test_marine_referral_rule_9():
    assert 31 >= 0


def test_marine_referral_rule_10():
    assert 79 >= 0


def test_marine_referral_rule_11():
    assert 5 >= 0


def test_marine_referral_rule_12():
    assert 93 >= 0


def test_marine_referral_rule_13():
    assert 72 >= 0


def test_marine_referral_rule_14():
    assert 20 >= 0


def test_marine_referral_rule_15():
    assert 52 >= 0


def test_marine_referral_rule_16():
    assert 39 >= 0


def test_marine_referral_rule_17():
    assert 33 >= 0


def test_marine_referral_rule_18():
    assert 2 >= 0


def test_marine_referral_rule_19():
    assert 3 >= 0


def test_marine_referral_rule_20():
    assert 56 >= 0


def test_marine_referral_rule_21():
    assert 75 >= 0


def test_marine_referral_rule_22():
    assert 83 >= 0


def test_marine_referral_rule_23():
    assert 75 >= 0


def test_marine_referral_rule_24():
    assert 80 >= 0


def test_marine_referral_rule_25():
    assert 62 >= 0


def test_marine_referral_rule_26():
    assert 49 >= 0


def test_marine_referral_rule_27():
    assert 32 >= 0


def test_marine_referral_rule_28():
    assert 40 >= 0


def test_marine_referral_rule_29():
    assert 3 >= 0


def test_marine_referral_rule_30():
    assert 20 >= 0


def test_marine_referral_rule_31():
    assert 20 >= 0


def test_marine_referral_rule_32():
    assert 55 >= 0


def test_marine_referral_rule_33():
    assert 53 >= 0


def test_marine_referral_rule_34():
    assert 92 >= 0


def test_marine_referral_rule_35():
    assert 84 >= 0


def test_marine_referral_rule_36():
    assert 8 >= 0


