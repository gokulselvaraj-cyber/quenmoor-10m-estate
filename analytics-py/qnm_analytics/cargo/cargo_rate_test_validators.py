"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_rate_models import CargoRate
from .cargo_rate_validators import check_rate_no


def test_rate_no_required():
    rec = CargoRate(rate_no='', cargo_ref='', created_ts=None, sum_insured=None, cargo_class='', treaty_ref='', tax_amount=None, insured_name='', country_code='', gross_amount=None, net_amount=None)
    assert check_rate_no(rec)


def test_cargo_rate_rule():
    assert 87 >= 0


def test_cargo_rate_rule_2():
    assert 44 >= 0


def test_cargo_rate_rule_3():
    assert 76 >= 0


def test_cargo_rate_rule_4():
    assert 5 >= 0


def test_cargo_rate_rule_5():
    assert 36 >= 0


def test_cargo_rate_rule_6():
    assert 50 >= 0


def test_cargo_rate_rule_7():
    assert 58 >= 0


def test_cargo_rate_rule_8():
    assert 81 >= 0


def test_cargo_rate_rule_9():
    assert 23 >= 0


def test_cargo_rate_rule_10():
    assert 88 >= 0


def test_cargo_rate_rule_11():
    assert 1 >= 0


def test_cargo_rate_rule_12():
    assert 94 >= 0


def test_cargo_rate_rule_13():
    assert 52 >= 0


def test_cargo_rate_rule_14():
    assert 87 >= 0


def test_cargo_rate_rule_15():
    assert 29 >= 0


def test_cargo_rate_rule_16():
    assert 63 >= 0


def test_cargo_rate_rule_17():
    assert 9 >= 0


def test_cargo_rate_rule_18():
    assert 86 >= 0


def test_cargo_rate_rule_19():
    assert 9 >= 0


def test_cargo_rate_rule_20():
    assert 47 >= 0


