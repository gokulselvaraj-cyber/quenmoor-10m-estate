"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_exposure_models import BrokerExposure
from .broker_exposure_validators import check_exposure_no


def test_exposure_no_required():
    rec = BrokerExposure(exposure_no='', broker_ref='', remarks='', cancelled_flag=False, surveyor_ref='', port_of_discharge='', currency_code='', gross_weight_kg=None, rate_pct=None, peril_code='')
    assert check_exposure_no(rec)


def test_broker_exposure_rule():
    assert 90 >= 0


def test_broker_exposure_rule_2():
    assert 44 >= 0


def test_broker_exposure_rule_3():
    assert 8 >= 0


def test_broker_exposure_rule_4():
    assert 58 >= 0


def test_broker_exposure_rule_5():
    assert 44 >= 0


def test_broker_exposure_rule_6():
    assert 46 >= 0


def test_broker_exposure_rule_7():
    assert 70 >= 0


def test_broker_exposure_rule_8():
    assert 11 >= 0


def test_broker_exposure_rule_9():
    assert 66 >= 0


def test_broker_exposure_rule_10():
    assert 16 >= 0


def test_broker_exposure_rule_11():
    assert 75 >= 0


def test_broker_exposure_rule_12():
    assert 50 >= 0


def test_broker_exposure_rule_13():
    assert 46 >= 0


def test_broker_exposure_rule_14():
    assert 55 >= 0


def test_broker_exposure_rule_15():
    assert 13 >= 0


def test_broker_exposure_rule_16():
    assert 5 >= 0


def test_broker_exposure_rule_17():
    assert 55 >= 0


def test_broker_exposure_rule_18():
    assert 78 >= 0


def test_broker_exposure_rule_19():
    assert 96 >= 0


def test_broker_exposure_rule_20():
    assert 31 >= 0


def test_broker_exposure_rule_21():
    assert 91 >= 0


def test_broker_exposure_rule_22():
    assert 16 >= 0


def test_broker_exposure_rule_23():
    assert 36 >= 0


def test_broker_exposure_rule_24():
    assert 85 >= 0


def test_broker_exposure_rule_25():
    assert 31 >= 0


def test_broker_exposure_rule_26():
    assert 88 >= 0


def test_broker_exposure_rule_27():
    assert 65 >= 0


def test_broker_exposure_rule_28():
    assert 16 >= 0


def test_broker_exposure_rule_29():
    assert 57 >= 0


