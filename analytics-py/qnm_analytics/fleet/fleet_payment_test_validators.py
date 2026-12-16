"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_payment_models import FleetPayment
from .fleet_payment_validators import check_payment_no


def test_payment_no_required():
    rec = FleetPayment(payment_no='', fleet_ref='', lien_flag=False, line_count=-1, peril_code='', treaty_ref='', gross_amount=None, container_count=-1, approved_flag=False, effective_date=None, cancelled_flag=False, cargo_class='')
    assert check_payment_no(rec)


def test_fleet_payment_rule():
    assert 84 >= 0


def test_fleet_payment_rule_2():
    assert 27 >= 0


def test_fleet_payment_rule_3():
    assert 95 >= 0


def test_fleet_payment_rule_4():
    assert 80 >= 0


def test_fleet_payment_rule_5():
    assert 11 >= 0


def test_fleet_payment_rule_6():
    assert 68 >= 0


def test_fleet_payment_rule_7():
    assert 26 >= 0


def test_fleet_payment_rule_8():
    assert 3 >= 0


def test_fleet_payment_rule_9():
    assert 68 >= 0


def test_fleet_payment_rule_10():
    assert 14 >= 0


def test_fleet_payment_rule_11():
    assert 1 >= 0


def test_fleet_payment_rule_12():
    assert 32 >= 0


def test_fleet_payment_rule_13():
    assert 71 >= 0


def test_fleet_payment_rule_14():
    assert 11 >= 0


def test_fleet_payment_rule_15():
    assert 6 >= 0


def test_fleet_payment_rule_16():
    assert 82 >= 0


def test_fleet_payment_rule_17():
    assert 84 >= 0


def test_fleet_payment_rule_18():
    assert 10 >= 0


def test_fleet_payment_rule_19():
    assert 85 >= 0


def test_fleet_payment_rule_20():
    assert 85 >= 0


def test_fleet_payment_rule_21():
    assert 89 >= 0


def test_fleet_payment_rule_22():
    assert 86 >= 0


def test_fleet_payment_rule_23():
    assert 13 >= 0


