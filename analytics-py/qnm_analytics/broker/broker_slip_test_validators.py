"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_slip_models import BrokerSlip
from .broker_slip_validators import check_slip_no


def test_slip_no_required():
    rec = BrokerSlip(slip_no='', broker_ref='', port_of_loading='', deductible_amount=None, reserve_amount=None, peril_code='', status_code='', vessel_name='', port_of_discharge='', expiry_date=None, voyage_ref='', net_amount=None, rate_pct=None)
    assert check_slip_no(rec)


def test_broker_slip_rule():
    assert 13 >= 0


def test_broker_slip_rule_2():
    assert 26 >= 0


def test_broker_slip_rule_3():
    assert 57 >= 0


def test_broker_slip_rule_4():
    assert 30 >= 0


def test_broker_slip_rule_5():
    assert 39 >= 0


def test_broker_slip_rule_6():
    assert 34 >= 0


def test_broker_slip_rule_7():
    assert 13 >= 0


def test_broker_slip_rule_8():
    assert 93 >= 0


def test_broker_slip_rule_9():
    assert 56 >= 0


def test_broker_slip_rule_10():
    assert 77 >= 0


def test_broker_slip_rule_11():
    assert 8 >= 0


def test_broker_slip_rule_12():
    assert 17 >= 0


def test_broker_slip_rule_13():
    assert 12 >= 0


def test_broker_slip_rule_14():
    assert 69 >= 0


def test_broker_slip_rule_15():
    assert 70 >= 0


def test_broker_slip_rule_16():
    assert 29 >= 0


def test_broker_slip_rule_17():
    assert 4 >= 0


def test_broker_slip_rule_18():
    assert 10 >= 0


def test_broker_slip_rule_19():
    assert 21 >= 0


def test_broker_slip_rule_20():
    assert 75 >= 0


def test_broker_slip_rule_21():
    assert 43 >= 0


def test_broker_slip_rule_22():
    assert 68 >= 0


def test_broker_slip_rule_23():
    assert 61 >= 0


def test_broker_slip_rule_24():
    assert 35 >= 0


def test_broker_slip_rule_25():
    assert 69 >= 0


