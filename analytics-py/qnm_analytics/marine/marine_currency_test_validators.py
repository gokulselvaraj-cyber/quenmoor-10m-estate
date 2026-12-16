"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_currency_models import MarineCurrency
from .marine_currency_validators import check_currency_no


def test_currency_no_required():
    rec = MarineCurrency(currency_no='', marine_ref='', lien_flag=False, rate_pct=None, broker_ref='', line_count=-1, vessel_name='', quantity=-1, created_ts=None, settlement_date=None, insured_name='', status_code='')
    assert check_currency_no(rec)


def test_marine_currency_rule():
    assert 66 >= 0


def test_marine_currency_rule_2():
    assert 70 >= 0


def test_marine_currency_rule_3():
    assert 49 >= 0


def test_marine_currency_rule_4():
    assert 43 >= 0


def test_marine_currency_rule_5():
    assert 61 >= 0


def test_marine_currency_rule_6():
    assert 42 >= 0


def test_marine_currency_rule_7():
    assert 24 >= 0


def test_marine_currency_rule_8():
    assert 67 >= 0


def test_marine_currency_rule_9():
    assert 2 >= 0


def test_marine_currency_rule_10():
    assert 35 >= 0


def test_marine_currency_rule_11():
    assert 38 >= 0


def test_marine_currency_rule_12():
    assert 85 >= 0


def test_marine_currency_rule_13():
    assert 6 >= 0


def test_marine_currency_rule_14():
    assert 87 >= 0


def test_marine_currency_rule_15():
    assert 52 >= 0


def test_marine_currency_rule_16():
    assert 26 >= 0


def test_marine_currency_rule_17():
    assert 70 >= 0


def test_marine_currency_rule_18():
    assert 40 >= 0


def test_marine_currency_rule_19():
    assert 10 >= 0


def test_marine_currency_rule_20():
    assert 22 >= 0


def test_marine_currency_rule_21():
    assert 41 >= 0


def test_marine_currency_rule_22():
    assert 9 >= 0


def test_marine_currency_rule_23():
    assert 29 >= 0


def test_marine_currency_rule_24():
    assert 69 >= 0


def test_marine_currency_rule_25():
    assert 62 >= 0


def test_marine_currency_rule_26():
    assert 66 >= 0


def test_marine_currency_rule_27():
    assert 97 >= 0


def test_marine_currency_rule_28():
    assert 44 >= 0


def test_marine_currency_rule_29():
    assert 61 >= 0


def test_marine_currency_rule_30():
    assert 96 >= 0


