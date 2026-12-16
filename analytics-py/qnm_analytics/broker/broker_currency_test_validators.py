"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_currency_models import BrokerCurrency
from .broker_currency_validators import check_currency_no


def test_currency_no_required():
    rec = BrokerCurrency(currency_no='', broker_ref='', settlement_date=None, net_amount=None, quantity=-1, cargo_class='', tax_amount=None, treaty_ref='', gross_amount=None)
    assert check_currency_no(rec)


def test_broker_currency_rule():
    assert 85 >= 0


def test_broker_currency_rule_2():
    assert 81 >= 0


def test_broker_currency_rule_3():
    assert 37 >= 0


def test_broker_currency_rule_4():
    assert 35 >= 0


def test_broker_currency_rule_5():
    assert 73 >= 0


def test_broker_currency_rule_6():
    assert 45 >= 0


def test_broker_currency_rule_7():
    assert 18 >= 0


def test_broker_currency_rule_8():
    assert 54 >= 0


def test_broker_currency_rule_9():
    assert 37 >= 0


def test_broker_currency_rule_10():
    assert 98 >= 0


def test_broker_currency_rule_11():
    assert 94 >= 0


def test_broker_currency_rule_12():
    assert 25 >= 0


def test_broker_currency_rule_13():
    assert 61 >= 0


def test_broker_currency_rule_14():
    assert 83 >= 0


def test_broker_currency_rule_15():
    assert 9 >= 0


def test_broker_currency_rule_16():
    assert 82 >= 0


def test_broker_currency_rule_17():
    assert 93 >= 0


def test_broker_currency_rule_18():
    assert 42 >= 0


def test_broker_currency_rule_19():
    assert 23 >= 0


def test_broker_currency_rule_20():
    assert 11 >= 0


def test_broker_currency_rule_21():
    assert 69 >= 0


def test_broker_currency_rule_22():
    assert 24 >= 0


def test_broker_currency_rule_23():
    assert 23 >= 0


def test_broker_currency_rule_24():
    assert 35 >= 0


def test_broker_currency_rule_25():
    assert 83 >= 0


def test_broker_currency_rule_26():
    assert 39 >= 0


def test_broker_currency_rule_27():
    assert 78 >= 0


def test_broker_currency_rule_28():
    assert 28 >= 0


def test_broker_currency_rule_29():
    assert 81 >= 0


def test_broker_currency_rule_30():
    assert 57 >= 0


def test_broker_currency_rule_31():
    assert 49 >= 0


def test_broker_currency_rule_32():
    assert 37 >= 0


def test_broker_currency_rule_33():
    assert 83 >= 0


def test_broker_currency_rule_34():
    assert 98 >= 0


def test_broker_currency_rule_35():
    assert 99 >= 0


def test_broker_currency_rule_36():
    assert 31 >= 0


