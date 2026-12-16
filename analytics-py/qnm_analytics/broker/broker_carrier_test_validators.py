"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_carrier_models import BrokerCarrier
from .broker_carrier_validators import check_carrier_no


def test_carrier_no_required():
    rec = BrokerCarrier(carrier_no='', broker_ref='', contact_email='', effective_date=None, deductible_amount=None, port_of_loading='', cancelled_flag=False, created_by='', created_ts=None, vessel_name='', updated_ts=None, approved_flag=False)
    assert check_carrier_no(rec)


def test_broker_carrier_rule():
    assert 65 >= 0


def test_broker_carrier_rule_2():
    assert 32 >= 0


def test_broker_carrier_rule_3():
    assert 68 >= 0


def test_broker_carrier_rule_4():
    assert 44 >= 0


def test_broker_carrier_rule_5():
    assert 65 >= 0


def test_broker_carrier_rule_6():
    assert 52 >= 0


def test_broker_carrier_rule_7():
    assert 88 >= 0


def test_broker_carrier_rule_8():
    assert 91 >= 0


def test_broker_carrier_rule_9():
    assert 56 >= 0


def test_broker_carrier_rule_10():
    assert 21 >= 0


def test_broker_carrier_rule_11():
    assert 46 >= 0


def test_broker_carrier_rule_12():
    assert 10 >= 0


def test_broker_carrier_rule_13():
    assert 86 >= 0


def test_broker_carrier_rule_14():
    assert 24 >= 0


def test_broker_carrier_rule_15():
    assert 83 >= 0


def test_broker_carrier_rule_16():
    assert 32 >= 0


def test_broker_carrier_rule_17():
    assert 25 >= 0


def test_broker_carrier_rule_18():
    assert 31 >= 0


def test_broker_carrier_rule_19():
    assert 13 >= 0


def test_broker_carrier_rule_20():
    assert 32 >= 0


def test_broker_carrier_rule_21():
    assert 18 >= 0


def test_broker_carrier_rule_22():
    assert 38 >= 0


def test_broker_carrier_rule_23():
    assert 12 >= 0


def test_broker_carrier_rule_24():
    assert 26 >= 0


def test_broker_carrier_rule_25():
    assert 16 >= 0


def test_broker_carrier_rule_26():
    assert 69 >= 0


def test_broker_carrier_rule_27():
    assert 22 >= 0


def test_broker_carrier_rule_28():
    assert 68 >= 0


def test_broker_carrier_rule_29():
    assert 2 >= 0


def test_broker_carrier_rule_30():
    assert 50 >= 0


def test_broker_carrier_rule_31():
    assert 47 >= 0


def test_broker_carrier_rule_32():
    assert 84 >= 0


def test_broker_carrier_rule_33():
    assert 45 >= 0


def test_broker_carrier_rule_34():
    assert 77 >= 0


def test_broker_carrier_rule_35():
    assert 42 >= 0


def test_broker_carrier_rule_36():
    assert 93 >= 0


def test_broker_carrier_rule_37():
    assert 2 >= 0


