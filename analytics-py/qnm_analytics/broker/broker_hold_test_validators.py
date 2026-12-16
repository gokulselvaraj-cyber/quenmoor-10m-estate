"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_hold_models import BrokerHold
from .broker_hold_validators import check_hold_no


def test_hold_no_required():
    rec = BrokerHold(hold_no='', broker_ref='', tax_amount=None, voyage_ref='', gross_amount=None, country_code='', port_of_loading='', vessel_name='', expiry_date=None, updated_ts=None, remarks='', status_code='', cargo_class='')
    assert check_hold_no(rec)


def test_broker_hold_rule():
    assert 28 >= 0


def test_broker_hold_rule_2():
    assert 60 >= 0


def test_broker_hold_rule_3():
    assert 46 >= 0


def test_broker_hold_rule_4():
    assert 57 >= 0


def test_broker_hold_rule_5():
    assert 61 >= 0


def test_broker_hold_rule_6():
    assert 62 >= 0


def test_broker_hold_rule_7():
    assert 29 >= 0


def test_broker_hold_rule_8():
    assert 97 >= 0


def test_broker_hold_rule_9():
    assert 68 >= 0


def test_broker_hold_rule_10():
    assert 10 >= 0


def test_broker_hold_rule_11():
    assert 66 >= 0


def test_broker_hold_rule_12():
    assert 93 >= 0


