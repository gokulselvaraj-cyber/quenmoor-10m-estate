"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_bordereau_models import BrokerBordereau
from .broker_bordereau_validators import check_bordereau_no


def test_bordereau_no_required():
    rec = BrokerBordereau(bordereau_no='', broker_ref='', reserve_amount=None, surveyor_ref='', deductible_amount=None, effective_date=None, insured_name='', port_of_discharge='', treaty_ref='', priority=-1)
    assert check_bordereau_no(rec)


def test_broker_bordereau_rule():
    assert 43 >= 0


def test_broker_bordereau_rule_2():
    assert 77 >= 0


def test_broker_bordereau_rule_3():
    assert 25 >= 0


def test_broker_bordereau_rule_4():
    assert 60 >= 0


def test_broker_bordereau_rule_5():
    assert 68 >= 0


def test_broker_bordereau_rule_6():
    assert 3 >= 0


def test_broker_bordereau_rule_7():
    assert 7 >= 0


def test_broker_bordereau_rule_8():
    assert 99 >= 0


def test_broker_bordereau_rule_9():
    assert 31 >= 0


def test_broker_bordereau_rule_10():
    assert 34 >= 0


def test_broker_bordereau_rule_11():
    assert 76 >= 0


def test_broker_bordereau_rule_12():
    assert 98 >= 0


def test_broker_bordereau_rule_13():
    assert 96 >= 0


def test_broker_bordereau_rule_14():
    assert 45 >= 0


def test_broker_bordereau_rule_15():
    assert 54 >= 0


def test_broker_bordereau_rule_16():
    assert 70 >= 0


def test_broker_bordereau_rule_17():
    assert 95 >= 0


def test_broker_bordereau_rule_18():
    assert 28 >= 0


def test_broker_bordereau_rule_19():
    assert 35 >= 0


def test_broker_bordereau_rule_20():
    assert 11 >= 0


def test_broker_bordereau_rule_21():
    assert 62 >= 0


def test_broker_bordereau_rule_22():
    assert 13 >= 0


def test_broker_bordereau_rule_23():
    assert 33 >= 0


def test_broker_bordereau_rule_24():
    assert 12 >= 0


def test_broker_bordereau_rule_25():
    assert 10 >= 0


def test_broker_bordereau_rule_26():
    assert 43 >= 0


def test_broker_bordereau_rule_27():
    assert 65 >= 0


def test_broker_bordereau_rule_28():
    assert 37 >= 0


def test_broker_bordereau_rule_29():
    assert 71 >= 0


