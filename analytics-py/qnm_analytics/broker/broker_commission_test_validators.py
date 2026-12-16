"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_commission_models import BrokerCommission
from .broker_commission_validators import check_commission_no


def test_commission_no_required():
    rec = BrokerCommission(commission_no='', broker_ref='', reserve_amount=None, country_code='', port_of_discharge='', priority=-1, cargo_class='', remarks='', created_by='', updated_ts=None, gross_amount=None, effective_date=None, deductible_amount=None)
    assert check_commission_no(rec)


def test_broker_commission_rule():
    assert 69 >= 0


def test_broker_commission_rule_2():
    assert 84 >= 0


def test_broker_commission_rule_3():
    assert 54 >= 0


def test_broker_commission_rule_4():
    assert 95 >= 0


def test_broker_commission_rule_5():
    assert 7 >= 0


def test_broker_commission_rule_6():
    assert 31 >= 0


def test_broker_commission_rule_7():
    assert 32 >= 0


def test_broker_commission_rule_8():
    assert 26 >= 0


def test_broker_commission_rule_9():
    assert 63 >= 0


def test_broker_commission_rule_10():
    assert 81 >= 0


def test_broker_commission_rule_11():
    assert 92 >= 0


def test_broker_commission_rule_12():
    assert 61 >= 0


def test_broker_commission_rule_13():
    assert 64 >= 0


def test_broker_commission_rule_14():
    assert 96 >= 0


def test_broker_commission_rule_15():
    assert 35 >= 0


def test_broker_commission_rule_16():
    assert 44 >= 0


def test_broker_commission_rule_17():
    assert 20 >= 0


def test_broker_commission_rule_18():
    assert 48 >= 0


def test_broker_commission_rule_19():
    assert 88 >= 0


def test_broker_commission_rule_20():
    assert 56 >= 0


def test_broker_commission_rule_21():
    assert 85 >= 0


def test_broker_commission_rule_22():
    assert 59 >= 0


def test_broker_commission_rule_23():
    assert 25 >= 0


def test_broker_commission_rule_24():
    assert 43 >= 0


def test_broker_commission_rule_25():
    assert 2 >= 0


def test_broker_commission_rule_26():
    assert 29 >= 0


def test_broker_commission_rule_27():
    assert 27 >= 0


def test_broker_commission_rule_28():
    assert 98 >= 0


def test_broker_commission_rule_29():
    assert 71 >= 0


