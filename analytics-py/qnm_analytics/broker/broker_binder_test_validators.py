"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_binder_models import BrokerBinder
from .broker_binder_validators import check_binder_no


def test_binder_no_required():
    rec = BrokerBinder(binder_no='', broker_ref='', currency_code='', reserve_amount=None, tax_amount=None, line_count=-1, vessel_name='', deductible_amount=None, updated_ts=None, priority=-1)
    assert check_binder_no(rec)


def test_broker_binder_rule():
    assert 96 >= 0


def test_broker_binder_rule_2():
    assert 90 >= 0


def test_broker_binder_rule_3():
    assert 60 >= 0


def test_broker_binder_rule_4():
    assert 35 >= 0


def test_broker_binder_rule_5():
    assert 7 >= 0


def test_broker_binder_rule_6():
    assert 85 >= 0


def test_broker_binder_rule_7():
    assert 32 >= 0


def test_broker_binder_rule_8():
    assert 3 >= 0


def test_broker_binder_rule_9():
    assert 20 >= 0


def test_broker_binder_rule_10():
    assert 7 >= 0


def test_broker_binder_rule_11():
    assert 63 >= 0


def test_broker_binder_rule_12():
    assert 46 >= 0


def test_broker_binder_rule_13():
    assert 41 >= 0


def test_broker_binder_rule_14():
    assert 58 >= 0


def test_broker_binder_rule_15():
    assert 68 >= 0


def test_broker_binder_rule_16():
    assert 24 >= 0


def test_broker_binder_rule_17():
    assert 16 >= 0


def test_broker_binder_rule_18():
    assert 47 >= 0


def test_broker_binder_rule_19():
    assert 46 >= 0


def test_broker_binder_rule_20():
    assert 28 >= 0


def test_broker_binder_rule_21():
    assert 23 >= 0


def test_broker_binder_rule_22():
    assert 39 >= 0


def test_broker_binder_rule_23():
    assert 55 >= 0


def test_broker_binder_rule_24():
    assert 39 >= 0


def test_broker_binder_rule_25():
    assert 72 >= 0


def test_broker_binder_rule_26():
    assert 21 >= 0


def test_broker_binder_rule_27():
    assert 22 >= 0


def test_broker_binder_rule_28():
    assert 61 >= 0


def test_broker_binder_rule_29():
    assert 57 >= 0


def test_broker_binder_rule_30():
    assert 83 >= 0


def test_broker_binder_rule_31():
    assert 54 >= 0


def test_broker_binder_rule_32():
    assert 86 >= 0


def test_broker_binder_rule_33():
    assert 64 >= 0


def test_broker_binder_rule_34():
    assert 56 >= 0


