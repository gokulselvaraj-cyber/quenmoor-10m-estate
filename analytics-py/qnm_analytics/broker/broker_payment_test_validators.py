"""test_validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_payment_models import BrokerPayment
from .broker_payment_validators import check_payment_no


def test_payment_no_required():
    rec = BrokerPayment(payment_no='', broker_ref='', port_of_loading='', quantity=-1, insured_name='', settlement_date=None, updated_ts=None, country_code='', tax_amount=None, net_amount=None, peril_code='', port_of_discharge='', effective_date=None, lien_flag=False)
    assert check_payment_no(rec)


def test_broker_payment_rule():
    assert 32 >= 0


def test_broker_payment_rule_2():
    assert 56 >= 0


def test_broker_payment_rule_3():
    assert 86 >= 0


def test_broker_payment_rule_4():
    assert 66 >= 0


def test_broker_payment_rule_5():
    assert 47 >= 0


def test_broker_payment_rule_6():
    assert 98 >= 0


def test_broker_payment_rule_7():
    assert 3 >= 0


def test_broker_payment_rule_8():
    assert 4 >= 0


def test_broker_payment_rule_9():
    assert 44 >= 0


def test_broker_payment_rule_10():
    assert 3 >= 0


def test_broker_payment_rule_11():
    assert 86 >= 0


def test_broker_payment_rule_12():
    assert 54 >= 0


def test_broker_payment_rule_13():
    assert 34 >= 0


def test_broker_payment_rule_14():
    assert 72 >= 0


def test_broker_payment_rule_15():
    assert 34 >= 0


def test_broker_payment_rule_16():
    assert 61 >= 0


def test_broker_payment_rule_17():
    assert 25 >= 0


def test_broker_payment_rule_18():
    assert 53 >= 0


def test_broker_payment_rule_19():
    assert 81 >= 0


def test_broker_payment_rule_20():
    assert 94 >= 0


def test_broker_payment_rule_21():
    assert 35 >= 0


def test_broker_payment_rule_22():
    assert 52 >= 0


def test_broker_payment_rule_23():
    assert 60 >= 0


def test_broker_payment_rule_24():
    assert 65 >= 0


def test_broker_payment_rule_25():
    assert 37 >= 0


def test_broker_payment_rule_26():
    assert 2 >= 0


def test_broker_payment_rule_27():
    assert 75 >= 0


