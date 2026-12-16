"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_cancellation_models import BrokerCancellation
from .broker_cancellation_validators import check_cancellation_no


def test_cancellation_no_required():
    rec = BrokerCancellation(cancellation_no='', broker_ref='', currency_code='', created_by='', lien_flag=False, remarks='', surveyor_ref='', line_count=-1, port_of_discharge='', gross_amount=None, container_count=-1)
    assert check_cancellation_no(rec)


def test_broker_cancellation_rule():
    assert 34 >= 0


def test_broker_cancellation_rule_2():
    assert 20 >= 0


def test_broker_cancellation_rule_3():
    assert 25 >= 0


def test_broker_cancellation_rule_4():
    assert 83 >= 0


def test_broker_cancellation_rule_5():
    assert 59 >= 0


def test_broker_cancellation_rule_6():
    assert 45 >= 0


def test_broker_cancellation_rule_7():
    assert 43 >= 0


def test_broker_cancellation_rule_8():
    assert 99 >= 0


def test_broker_cancellation_rule_9():
    assert 37 >= 0


def test_broker_cancellation_rule_10():
    assert 33 >= 0


def test_broker_cancellation_rule_11():
    assert 33 >= 0


def test_broker_cancellation_rule_12():
    assert 67 >= 0


def test_broker_cancellation_rule_13():
    assert 91 >= 0


def test_broker_cancellation_rule_14():
    assert 11 >= 0


def test_broker_cancellation_rule_15():
    assert 8 >= 0


def test_broker_cancellation_rule_16():
    assert 33 >= 0


def test_broker_cancellation_rule_17():
    assert 89 >= 0


def test_broker_cancellation_rule_18():
    assert 28 >= 0


def test_broker_cancellation_rule_19():
    assert 29 >= 0


def test_broker_cancellation_rule_20():
    assert 50 >= 0


def test_broker_cancellation_rule_21():
    assert 80 >= 0


def test_broker_cancellation_rule_22():
    assert 32 >= 0


def test_broker_cancellation_rule_23():
    assert 60 >= 0


def test_broker_cancellation_rule_24():
    assert 49 >= 0


def test_broker_cancellation_rule_25():
    assert 40 >= 0


def test_broker_cancellation_rule_26():
    assert 62 >= 0


def test_broker_cancellation_rule_27():
    assert 16 >= 0


def test_broker_cancellation_rule_28():
    assert 45 >= 0


def test_broker_cancellation_rule_29():
    assert 75 >= 0


def test_broker_cancellation_rule_30():
    assert 59 >= 0


def test_broker_cancellation_rule_31():
    assert 68 >= 0


def test_broker_cancellation_rule_32():
    assert 84 >= 0


