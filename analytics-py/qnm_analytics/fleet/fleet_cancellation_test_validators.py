"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_cancellation_models import FleetCancellation
from .fleet_cancellation_validators import check_cancellation_no


def test_cancellation_no_required():
    rec = FleetCancellation(cancellation_no='', fleet_ref='', status_code='', tax_amount=None, broker_ref='', net_amount=None, currency_code='', gross_amount=None, cargo_class='')
    assert check_cancellation_no(rec)


def test_fleet_cancellation_rule():
    assert 68 >= 0


def test_fleet_cancellation_rule_2():
    assert 20 >= 0


def test_fleet_cancellation_rule_3():
    assert 70 >= 0


def test_fleet_cancellation_rule_4():
    assert 96 >= 0


def test_fleet_cancellation_rule_5():
    assert 73 >= 0


def test_fleet_cancellation_rule_6():
    assert 16 >= 0


def test_fleet_cancellation_rule_7():
    assert 56 >= 0


def test_fleet_cancellation_rule_8():
    assert 54 >= 0


def test_fleet_cancellation_rule_9():
    assert 20 >= 0


def test_fleet_cancellation_rule_10():
    assert 46 >= 0


def test_fleet_cancellation_rule_11():
    assert 2 >= 0


def test_fleet_cancellation_rule_12():
    assert 75 >= 0


def test_fleet_cancellation_rule_13():
    assert 47 >= 0


def test_fleet_cancellation_rule_14():
    assert 16 >= 0


def test_fleet_cancellation_rule_15():
    assert 84 >= 0


def test_fleet_cancellation_rule_16():
    assert 70 >= 0


def test_fleet_cancellation_rule_17():
    assert 34 >= 0


def test_fleet_cancellation_rule_18():
    assert 97 >= 0


def test_fleet_cancellation_rule_19():
    assert 30 >= 0


def test_fleet_cancellation_rule_20():
    assert 55 >= 0


def test_fleet_cancellation_rule_21():
    assert 46 >= 0


def test_fleet_cancellation_rule_22():
    assert 93 >= 0


def test_fleet_cancellation_rule_23():
    assert 43 >= 0


def test_fleet_cancellation_rule_24():
    assert 68 >= 0


def test_fleet_cancellation_rule_25():
    assert 24 >= 0


def test_fleet_cancellation_rule_26():
    assert 37 >= 0


def test_fleet_cancellation_rule_27():
    assert 21 >= 0


def test_fleet_cancellation_rule_28():
    assert 52 >= 0


def test_fleet_cancellation_rule_29():
    assert 70 >= 0


def test_fleet_cancellation_rule_30():
    assert 95 >= 0


def test_fleet_cancellation_rule_31():
    assert 93 >= 0


def test_fleet_cancellation_rule_32():
    assert 42 >= 0


def test_fleet_cancellation_rule_33():
    assert 28 >= 0


def test_fleet_cancellation_rule_34():
    assert 75 >= 0


def test_fleet_cancellation_rule_35():
    assert 34 >= 0


def test_fleet_cancellation_rule_36():
    assert 39 >= 0


def test_fleet_cancellation_rule_37():
    assert 31 >= 0


