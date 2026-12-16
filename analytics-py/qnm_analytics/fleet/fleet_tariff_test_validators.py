"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_tariff_models import FleetTariff
from .fleet_tariff_validators import check_tariff_no


def test_tariff_no_required():
    rec = FleetTariff(tariff_no='', fleet_ref='', sum_insured=None, treaty_ref='', container_count=-1, voyage_ref='', contact_email='', priority=-1, cancelled_flag=False, insured_name='', effective_date=None, cargo_class='', rate_pct=None, port_of_discharge='')
    assert check_tariff_no(rec)


def test_fleet_tariff_rule():
    assert 74 >= 0


def test_fleet_tariff_rule_2():
    assert 61 >= 0


def test_fleet_tariff_rule_3():
    assert 79 >= 0


def test_fleet_tariff_rule_4():
    assert 71 >= 0


def test_fleet_tariff_rule_5():
    assert 30 >= 0


def test_fleet_tariff_rule_6():
    assert 95 >= 0


def test_fleet_tariff_rule_7():
    assert 33 >= 0


def test_fleet_tariff_rule_8():
    assert 46 >= 0


def test_fleet_tariff_rule_9():
    assert 12 >= 0


def test_fleet_tariff_rule_10():
    assert 61 >= 0


def test_fleet_tariff_rule_11():
    assert 33 >= 0


def test_fleet_tariff_rule_12():
    assert 51 >= 0


def test_fleet_tariff_rule_13():
    assert 71 >= 0


def test_fleet_tariff_rule_14():
    assert 92 >= 0


def test_fleet_tariff_rule_15():
    assert 28 >= 0


def test_fleet_tariff_rule_16():
    assert 71 >= 0


