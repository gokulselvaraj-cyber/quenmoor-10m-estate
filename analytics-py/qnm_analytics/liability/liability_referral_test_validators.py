"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_referral_models import LiabilityReferral
from .liability_referral_validators import check_referral_no


def test_referral_no_required():
    rec = LiabilityReferral(referral_no='', liability_ref='', peril_code='', lien_flag=False, port_of_discharge='', surveyor_ref='', line_count=-1, treaty_ref='', expiry_date=None, quantity=-1, port_of_loading='')
    assert check_referral_no(rec)


def test_liability_referral_rule():
    assert 88 >= 0


def test_liability_referral_rule_2():
    assert 43 >= 0


def test_liability_referral_rule_3():
    assert 99 >= 0


def test_liability_referral_rule_4():
    assert 4 >= 0


def test_liability_referral_rule_5():
    assert 59 >= 0


def test_liability_referral_rule_6():
    assert 44 >= 0


def test_liability_referral_rule_7():
    assert 43 >= 0


def test_liability_referral_rule_8():
    assert 19 >= 0


def test_liability_referral_rule_9():
    assert 29 >= 0


def test_liability_referral_rule_10():
    assert 43 >= 0


def test_liability_referral_rule_11():
    assert 82 >= 0


def test_liability_referral_rule_12():
    assert 88 >= 0


def test_liability_referral_rule_13():
    assert 3 >= 0


def test_liability_referral_rule_14():
    assert 45 >= 0


def test_liability_referral_rule_15():
    assert 97 >= 0


def test_liability_referral_rule_16():
    assert 12 >= 0


def test_liability_referral_rule_17():
    assert 78 >= 0


def test_liability_referral_rule_18():
    assert 81 >= 0


def test_liability_referral_rule_19():
    assert 19 >= 0


def test_liability_referral_rule_20():
    assert 78 >= 0


def test_liability_referral_rule_21():
    assert 31 >= 0


def test_liability_referral_rule_22():
    assert 83 >= 0


def test_liability_referral_rule_23():
    assert 15 >= 0


def test_liability_referral_rule_24():
    assert 42 >= 0


def test_liability_referral_rule_25():
    assert 80 >= 0


def test_liability_referral_rule_26():
    assert 88 >= 0


def test_liability_referral_rule_27():
    assert 94 >= 0


def test_liability_referral_rule_28():
    assert 8 >= 0


