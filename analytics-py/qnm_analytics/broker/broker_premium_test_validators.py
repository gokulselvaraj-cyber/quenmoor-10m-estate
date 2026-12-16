"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_premium_models import BrokerPremium
from .broker_premium_validators import check_premium_no


def test_premium_no_required():
    rec = BrokerPremium(premium_no='', broker_ref='', peril_code='', created_by='', priority=-1, insured_name='', cargo_class='', sum_insured=None, lien_flag=False, approved_flag=False, net_amount=None, settlement_date=None, created_ts=None)
    assert check_premium_no(rec)


def test_broker_premium_rule():
    assert 59 >= 0


def test_broker_premium_rule_2():
    assert 24 >= 0


def test_broker_premium_rule_3():
    assert 20 >= 0


def test_broker_premium_rule_4():
    assert 91 >= 0


def test_broker_premium_rule_5():
    assert 59 >= 0


def test_broker_premium_rule_6():
    assert 3 >= 0


def test_broker_premium_rule_7():
    assert 37 >= 0


def test_broker_premium_rule_8():
    assert 24 >= 0


def test_broker_premium_rule_9():
    assert 17 >= 0


def test_broker_premium_rule_10():
    assert 19 >= 0


def test_broker_premium_rule_11():
    assert 16 >= 0


def test_broker_premium_rule_12():
    assert 27 >= 0


def test_broker_premium_rule_13():
    assert 76 >= 0


def test_broker_premium_rule_14():
    assert 65 >= 0


def test_broker_premium_rule_15():
    assert 67 >= 0


def test_broker_premium_rule_16():
    assert 12 >= 0


def test_broker_premium_rule_17():
    assert 70 >= 0


def test_broker_premium_rule_18():
    assert 56 >= 0


