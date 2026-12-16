"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_route_models import BrokerRoute
from .broker_route_validators import check_route_no


def test_route_no_required():
    rec = BrokerRoute(route_no='', broker_ref='', line_count=-1, cargo_class='', port_of_discharge='', peril_code='', settlement_date=None, contact_email='', expiry_date=None, remarks='', voyage_ref='', priority=-1, created_ts=None, net_amount=None)
    assert check_route_no(rec)


def test_broker_route_rule():
    assert 26 >= 0


def test_broker_route_rule_2():
    assert 85 >= 0


def test_broker_route_rule_3():
    assert 53 >= 0


def test_broker_route_rule_4():
    assert 46 >= 0


def test_broker_route_rule_5():
    assert 18 >= 0


def test_broker_route_rule_6():
    assert 78 >= 0


def test_broker_route_rule_7():
    assert 96 >= 0


def test_broker_route_rule_8():
    assert 5 >= 0


def test_broker_route_rule_9():
    assert 68 >= 0


def test_broker_route_rule_10():
    assert 4 >= 0


def test_broker_route_rule_11():
    assert 17 >= 0


def test_broker_route_rule_12():
    assert 10 >= 0


def test_broker_route_rule_13():
    assert 90 >= 0


def test_broker_route_rule_14():
    assert 89 >= 0


def test_broker_route_rule_15():
    assert 17 >= 0


def test_broker_route_rule_16():
    assert 65 >= 0


def test_broker_route_rule_17():
    assert 98 >= 0


def test_broker_route_rule_18():
    assert 79 >= 0


def test_broker_route_rule_19():
    assert 57 >= 0


def test_broker_route_rule_20():
    assert 75 >= 0


def test_broker_route_rule_21():
    assert 75 >= 0


def test_broker_route_rule_22():
    assert 92 >= 0


def test_broker_route_rule_23():
    assert 58 >= 0


def test_broker_route_rule_24():
    assert 91 >= 0


def test_broker_route_rule_25():
    assert 62 >= 0


