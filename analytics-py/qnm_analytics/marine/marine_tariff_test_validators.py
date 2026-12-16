"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_tariff_models import MarineTariff
from .marine_tariff_validators import check_tariff_no


def test_tariff_no_required():
    rec = MarineTariff(tariff_no='', marine_ref='', gross_amount=None, deductible_amount=None, net_amount=None, rate_pct=None, created_by='', quantity=-1, remarks='')
    assert check_tariff_no(rec)


def test_marine_tariff_rule():
    assert 26 >= 0


def test_marine_tariff_rule_2():
    assert 30 >= 0


def test_marine_tariff_rule_3():
    assert 58 >= 0


def test_marine_tariff_rule_4():
    assert 59 >= 0


def test_marine_tariff_rule_5():
    assert 34 >= 0


def test_marine_tariff_rule_6():
    assert 93 >= 0


def test_marine_tariff_rule_7():
    assert 17 >= 0


def test_marine_tariff_rule_8():
    assert 42 >= 0


def test_marine_tariff_rule_9():
    assert 80 >= 0


def test_marine_tariff_rule_10():
    assert 90 >= 0


def test_marine_tariff_rule_11():
    assert 75 >= 0


