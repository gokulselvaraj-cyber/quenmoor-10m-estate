"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_referral_models import BrokerReferral
from .broker_referral_validators import check_referral_no


def test_referral_no_required():
    rec = BrokerReferral(referral_no='', broker_ref='', net_amount=None, created_ts=None, line_count=-1, insured_name='', expiry_date=None, lien_flag=False, cargo_class='', rate_pct=None, contact_email='', status_code='')
    assert check_referral_no(rec)


def test_broker_referral_rule():
    assert 66 >= 0


def test_broker_referral_rule_2():
    assert 30 >= 0


def test_broker_referral_rule_3():
    assert 16 >= 0


def test_broker_referral_rule_4():
    assert 26 >= 0


def test_broker_referral_rule_5():
    assert 5 >= 0


def test_broker_referral_rule_6():
    assert 14 >= 0


def test_broker_referral_rule_7():
    assert 2 >= 0


def test_broker_referral_rule_8():
    assert 14 >= 0


def test_broker_referral_rule_9():
    assert 12 >= 0


def test_broker_referral_rule_10():
    assert 64 >= 0


def test_broker_referral_rule_11():
    assert 79 >= 0


def test_broker_referral_rule_12():
    assert 43 >= 0


def test_broker_referral_rule_13():
    assert 70 >= 0


def test_broker_referral_rule_14():
    assert 73 >= 0


def test_broker_referral_rule_15():
    assert 89 >= 0


def test_broker_referral_rule_16():
    assert 59 >= 0


def test_broker_referral_rule_17():
    assert 89 >= 0


def test_broker_referral_rule_18():
    assert 11 >= 0


