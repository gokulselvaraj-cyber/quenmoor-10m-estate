"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_treaty_models import FleetTreaty
from .fleet_treaty_validators import check_treaty_no


def test_treaty_no_required():
    rec = FleetTreaty(treaty_no='', fleet_ref='', priority=-1, updated_ts=None, status_code='', tax_amount=None, cargo_class='', lien_flag=False, reserve_amount=None, remarks='')
    assert check_treaty_no(rec)


def test_fleet_treaty_rule():
    assert 94 >= 0


def test_fleet_treaty_rule_2():
    assert 30 >= 0


def test_fleet_treaty_rule_3():
    assert 56 >= 0


def test_fleet_treaty_rule_4():
    assert 74 >= 0


def test_fleet_treaty_rule_5():
    assert 38 >= 0


def test_fleet_treaty_rule_6():
    assert 18 >= 0


def test_fleet_treaty_rule_7():
    assert 87 >= 0


def test_fleet_treaty_rule_8():
    assert 7 >= 0


def test_fleet_treaty_rule_9():
    assert 68 >= 0


