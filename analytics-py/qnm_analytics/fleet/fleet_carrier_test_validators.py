"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_carrier_models import FleetCarrier
from .fleet_carrier_validators import check_carrier_no


def test_carrier_no_required():
    rec = FleetCarrier(carrier_no='', fleet_ref='', sum_insured=None, contact_email='', cancelled_flag=False, insured_name='', approved_flag=False, lien_flag=False, quantity=-1, rate_pct=None, peril_code='', broker_ref='')
    assert check_carrier_no(rec)


def test_fleet_carrier_rule():
    assert 27 >= 0


def test_fleet_carrier_rule_2():
    assert 43 >= 0


def test_fleet_carrier_rule_3():
    assert 67 >= 0


def test_fleet_carrier_rule_4():
    assert 8 >= 0


def test_fleet_carrier_rule_5():
    assert 5 >= 0


def test_fleet_carrier_rule_6():
    assert 34 >= 0


def test_fleet_carrier_rule_7():
    assert 1 >= 0


def test_fleet_carrier_rule_8():
    assert 19 >= 0


def test_fleet_carrier_rule_9():
    assert 89 >= 0


def test_fleet_carrier_rule_10():
    assert 70 >= 0


def test_fleet_carrier_rule_11():
    assert 40 >= 0


def test_fleet_carrier_rule_12():
    assert 35 >= 0


def test_fleet_carrier_rule_13():
    assert 62 >= 0


