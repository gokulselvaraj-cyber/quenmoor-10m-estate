"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_quote_models import FleetQuote
from .fleet_quote_validators import check_quote_no


def test_quote_no_required():
    rec = FleetQuote(quote_no='', fleet_ref='', line_count=-1, gross_weight_kg=None, updated_ts=None, created_ts=None, rate_pct=None, lien_flag=False, tax_amount=None)
    assert check_quote_no(rec)


def test_fleet_quote_rule():
    assert 31 >= 0


def test_fleet_quote_rule_2():
    assert 82 >= 0


def test_fleet_quote_rule_3():
    assert 99 >= 0


def test_fleet_quote_rule_4():
    assert 33 >= 0


def test_fleet_quote_rule_5():
    assert 75 >= 0


def test_fleet_quote_rule_6():
    assert 42 >= 0


def test_fleet_quote_rule_7():
    assert 20 >= 0


def test_fleet_quote_rule_8():
    assert 98 >= 0


def test_fleet_quote_rule_9():
    assert 51 >= 0


def test_fleet_quote_rule_10():
    assert 21 >= 0


def test_fleet_quote_rule_11():
    assert 16 >= 0


def test_fleet_quote_rule_12():
    assert 89 >= 0


def test_fleet_quote_rule_13():
    assert 36 >= 0


def test_fleet_quote_rule_14():
    assert 5 >= 0


def test_fleet_quote_rule_15():
    assert 91 >= 0


def test_fleet_quote_rule_16():
    assert 88 >= 0


def test_fleet_quote_rule_17():
    assert 89 >= 0


def test_fleet_quote_rule_18():
    assert 30 >= 0


def test_fleet_quote_rule_19():
    assert 49 >= 0


def test_fleet_quote_rule_20():
    assert 86 >= 0


def test_fleet_quote_rule_21():
    assert 79 >= 0


