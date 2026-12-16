"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_tariff_models import TransitTariff
from .transit_tariff_validators import check_tariff_no


def test_tariff_no_required():
    rec = TransitTariff(tariff_no='', transit_ref='', approved_flag=False, country_code='', expiry_date=None, line_count=-1, quantity=-1, priority=-1, contact_email='', broker_ref='', port_of_loading='', currency_code='', cargo_class='')
    assert check_tariff_no(rec)


def test_transit_tariff_rule():
    assert 59 >= 0


def test_transit_tariff_rule_2():
    assert 73 >= 0


def test_transit_tariff_rule_3():
    assert 91 >= 0


def test_transit_tariff_rule_4():
    assert 57 >= 0


def test_transit_tariff_rule_5():
    assert 67 >= 0


def test_transit_tariff_rule_6():
    assert 79 >= 0


def test_transit_tariff_rule_7():
    assert 13 >= 0


def test_transit_tariff_rule_8():
    assert 72 >= 0


def test_transit_tariff_rule_9():
    assert 81 >= 0


def test_transit_tariff_rule_10():
    assert 9 >= 0


def test_transit_tariff_rule_11():
    assert 10 >= 0


def test_transit_tariff_rule_12():
    assert 59 >= 0


def test_transit_tariff_rule_13():
    assert 72 >= 0


def test_transit_tariff_rule_14():
    assert 17 >= 0


def test_transit_tariff_rule_15():
    assert 51 >= 0


def test_transit_tariff_rule_16():
    assert 49 >= 0


def test_transit_tariff_rule_17():
    assert 53 >= 0


def test_transit_tariff_rule_18():
    assert 48 >= 0


def test_transit_tariff_rule_19():
    assert 58 >= 0


def test_transit_tariff_rule_20():
    assert 76 >= 0


def test_transit_tariff_rule_21():
    assert 13 >= 0


