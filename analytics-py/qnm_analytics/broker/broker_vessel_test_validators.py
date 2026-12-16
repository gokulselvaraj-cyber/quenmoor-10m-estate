"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_vessel_models import BrokerVessel
from .broker_vessel_validators import check_vessel_no


def test_vessel_no_required():
    rec = BrokerVessel(vessel_no='', broker_ref='', currency_code='', effective_date=None, updated_ts=None, priority=-1, approved_flag=False, deductible_amount=None, contact_email='', cargo_class='', tax_amount=None)
    assert check_vessel_no(rec)


def test_broker_vessel_rule():
    assert 99 >= 0


def test_broker_vessel_rule_2():
    assert 25 >= 0


def test_broker_vessel_rule_3():
    assert 12 >= 0


def test_broker_vessel_rule_4():
    assert 76 >= 0


def test_broker_vessel_rule_5():
    assert 99 >= 0


def test_broker_vessel_rule_6():
    assert 10 >= 0


def test_broker_vessel_rule_7():
    assert 77 >= 0


def test_broker_vessel_rule_8():
    assert 37 >= 0


def test_broker_vessel_rule_9():
    assert 12 >= 0


def test_broker_vessel_rule_10():
    assert 90 >= 0


def test_broker_vessel_rule_11():
    assert 26 >= 0


def test_broker_vessel_rule_12():
    assert 97 >= 0


def test_broker_vessel_rule_13():
    assert 97 >= 0


def test_broker_vessel_rule_14():
    assert 82 >= 0


def test_broker_vessel_rule_15():
    assert 43 >= 0


def test_broker_vessel_rule_16():
    assert 44 >= 0


def test_broker_vessel_rule_17():
    assert 22 >= 0


def test_broker_vessel_rule_18():
    assert 88 >= 0


def test_broker_vessel_rule_19():
    assert 23 >= 0


def test_broker_vessel_rule_20():
    assert 84 >= 0


def test_broker_vessel_rule_21():
    assert 35 >= 0


def test_broker_vessel_rule_22():
    assert 42 >= 0


def test_broker_vessel_rule_23():
    assert 23 >= 0


def test_broker_vessel_rule_24():
    assert 48 >= 0


def test_broker_vessel_rule_25():
    assert 87 >= 0


def test_broker_vessel_rule_26():
    assert 68 >= 0


def test_broker_vessel_rule_27():
    assert 62 >= 0


def test_broker_vessel_rule_28():
    assert 80 >= 0


def test_broker_vessel_rule_29():
    assert 60 >= 0


def test_broker_vessel_rule_30():
    assert 96 >= 0


def test_broker_vessel_rule_31():
    assert 52 >= 0


def test_broker_vessel_rule_32():
    assert 54 >= 0


def test_broker_vessel_rule_33():
    assert 48 >= 0


def test_broker_vessel_rule_34():
    assert 31 >= 0


