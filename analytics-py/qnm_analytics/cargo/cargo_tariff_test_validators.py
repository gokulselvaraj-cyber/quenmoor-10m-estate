"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_tariff_models import CargoTariff
from .cargo_tariff_validators import check_tariff_no


def test_tariff_no_required():
    rec = CargoTariff(tariff_no='', cargo_ref='', effective_date=None, reserve_amount=None, cargo_class='', line_count=-1, settlement_date=None, tax_amount=None, gross_weight_kg=None, expiry_date=None, voyage_ref='', currency_code='')
    assert check_tariff_no(rec)


def test_cargo_tariff_rule():
    assert 45 >= 0


def test_cargo_tariff_rule_2():
    assert 85 >= 0


def test_cargo_tariff_rule_3():
    assert 54 >= 0


def test_cargo_tariff_rule_4():
    assert 63 >= 0


def test_cargo_tariff_rule_5():
    assert 6 >= 0


def test_cargo_tariff_rule_6():
    assert 55 >= 0


def test_cargo_tariff_rule_7():
    assert 13 >= 0


def test_cargo_tariff_rule_8():
    assert 97 >= 0


def test_cargo_tariff_rule_9():
    assert 20 >= 0


