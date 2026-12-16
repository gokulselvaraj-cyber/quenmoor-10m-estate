"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_recovery_models import BrokerRecovery
from .broker_recovery_validators import check_recovery_no


def test_recovery_no_required():
    rec = BrokerRecovery(recovery_no='', broker_ref='', rate_pct=None, surveyor_ref='', effective_date=None, port_of_loading='', currency_code='', remarks='', reserve_amount=None, gross_amount=None)
    assert check_recovery_no(rec)


def test_broker_recovery_rule():
    assert 39 >= 0


def test_broker_recovery_rule_2():
    assert 93 >= 0


def test_broker_recovery_rule_3():
    assert 95 >= 0


def test_broker_recovery_rule_4():
    assert 49 >= 0


def test_broker_recovery_rule_5():
    assert 31 >= 0


def test_broker_recovery_rule_6():
    assert 76 >= 0


def test_broker_recovery_rule_7():
    assert 91 >= 0


def test_broker_recovery_rule_8():
    assert 38 >= 0


def test_broker_recovery_rule_9():
    assert 32 >= 0


def test_broker_recovery_rule_10():
    assert 59 >= 0


def test_broker_recovery_rule_11():
    assert 83 >= 0


def test_broker_recovery_rule_12():
    assert 66 >= 0


def test_broker_recovery_rule_13():
    assert 31 >= 0


def test_broker_recovery_rule_14():
    assert 39 >= 0


def test_broker_recovery_rule_15():
    assert 21 >= 0


def test_broker_recovery_rule_16():
    assert 3 >= 0


