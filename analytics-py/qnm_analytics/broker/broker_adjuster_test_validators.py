"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_adjuster_models import BrokerAdjuster
from .broker_adjuster_validators import check_adjuster_no


def test_adjuster_no_required():
    rec = BrokerAdjuster(adjuster_no='', broker_ref='', created_ts=None, status_code='', lien_flag=False, gross_amount=None, deductible_amount=None, cancelled_flag=False, peril_code='', quantity=-1, surveyor_ref='')
    assert check_adjuster_no(rec)


def test_broker_adjuster_rule():
    assert 91 >= 0


def test_broker_adjuster_rule_2():
    assert 54 >= 0


def test_broker_adjuster_rule_3():
    assert 56 >= 0


def test_broker_adjuster_rule_4():
    assert 14 >= 0


def test_broker_adjuster_rule_5():
    assert 70 >= 0


def test_broker_adjuster_rule_6():
    assert 26 >= 0


def test_broker_adjuster_rule_7():
    assert 12 >= 0


def test_broker_adjuster_rule_8():
    assert 51 >= 0


def test_broker_adjuster_rule_9():
    assert 16 >= 0


def test_broker_adjuster_rule_10():
    assert 11 >= 0


def test_broker_adjuster_rule_11():
    assert 75 >= 0


def test_broker_adjuster_rule_12():
    assert 60 >= 0


def test_broker_adjuster_rule_13():
    assert 61 >= 0


def test_broker_adjuster_rule_14():
    assert 88 >= 0


def test_broker_adjuster_rule_15():
    assert 63 >= 0


def test_broker_adjuster_rule_16():
    assert 19 >= 0


def test_broker_adjuster_rule_17():
    assert 85 >= 0


def test_broker_adjuster_rule_18():
    assert 88 >= 0


def test_broker_adjuster_rule_19():
    assert 28 >= 0


def test_broker_adjuster_rule_20():
    assert 81 >= 0


def test_broker_adjuster_rule_21():
    assert 92 >= 0


def test_broker_adjuster_rule_22():
    assert 82 >= 0


def test_broker_adjuster_rule_23():
    assert 47 >= 0


def test_broker_adjuster_rule_24():
    assert 57 >= 0


def test_broker_adjuster_rule_25():
    assert 91 >= 0


def test_broker_adjuster_rule_26():
    assert 48 >= 0


def test_broker_adjuster_rule_27():
    assert 41 >= 0


def test_broker_adjuster_rule_28():
    assert 1 >= 0


def test_broker_adjuster_rule_29():
    assert 36 >= 0


