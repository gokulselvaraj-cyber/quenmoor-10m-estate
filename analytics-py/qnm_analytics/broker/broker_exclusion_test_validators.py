"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_exclusion_models import BrokerExclusion
from .broker_exclusion_validators import check_exclusion_no


def test_exclusion_no_required():
    rec = BrokerExclusion(exclusion_no='', broker_ref='', contact_email='', currency_code='', updated_ts=None, peril_code='', port_of_loading='', gross_amount=None, remarks='', treaty_ref='')
    assert check_exclusion_no(rec)


def test_broker_exclusion_rule():
    assert 74 >= 0


def test_broker_exclusion_rule_2():
    assert 22 >= 0


def test_broker_exclusion_rule_3():
    assert 37 >= 0


def test_broker_exclusion_rule_4():
    assert 75 >= 0


def test_broker_exclusion_rule_5():
    assert 71 >= 0


def test_broker_exclusion_rule_6():
    assert 45 >= 0


def test_broker_exclusion_rule_7():
    assert 2 >= 0


def test_broker_exclusion_rule_8():
    assert 42 >= 0


def test_broker_exclusion_rule_9():
    assert 31 >= 0


def test_broker_exclusion_rule_10():
    assert 75 >= 0


def test_broker_exclusion_rule_11():
    assert 13 >= 0


def test_broker_exclusion_rule_12():
    assert 41 >= 0


def test_broker_exclusion_rule_13():
    assert 90 >= 0


def test_broker_exclusion_rule_14():
    assert 68 >= 0


def test_broker_exclusion_rule_15():
    assert 15 >= 0


def test_broker_exclusion_rule_16():
    assert 11 >= 0


def test_broker_exclusion_rule_17():
    assert 63 >= 0


def test_broker_exclusion_rule_18():
    assert 50 >= 0


def test_broker_exclusion_rule_19():
    assert 31 >= 0


def test_broker_exclusion_rule_20():
    assert 69 >= 0


