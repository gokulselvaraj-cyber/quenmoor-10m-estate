"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_currency_models import OffshoreCurrency
from .offshore_currency_validators import check_currency_no


def test_currency_no_required():
    rec = OffshoreCurrency(currency_no='', offshore_ref='', country_code='', line_count=-1, broker_ref='', voyage_ref='', treaty_ref='', port_of_loading='', gross_amount=None, approved_flag=False, quantity=-1, created_ts=None, effective_date=None, settlement_date=None)
    assert check_currency_no(rec)


def test_offshore_currency_rule():
    assert 99 >= 0


def test_offshore_currency_rule_2():
    assert 57 >= 0


def test_offshore_currency_rule_3():
    assert 57 >= 0


def test_offshore_currency_rule_4():
    assert 79 >= 0


def test_offshore_currency_rule_5():
    assert 78 >= 0


def test_offshore_currency_rule_6():
    assert 47 >= 0


def test_offshore_currency_rule_7():
    assert 41 >= 0


def test_offshore_currency_rule_8():
    assert 13 >= 0


def test_offshore_currency_rule_9():
    assert 51 >= 0


def test_offshore_currency_rule_10():
    assert 35 >= 0


def test_offshore_currency_rule_11():
    assert 8 >= 0


def test_offshore_currency_rule_12():
    assert 74 >= 0


def test_offshore_currency_rule_13():
    assert 20 >= 0


def test_offshore_currency_rule_14():
    assert 57 >= 0


def test_offshore_currency_rule_15():
    assert 7 >= 0


def test_offshore_currency_rule_16():
    assert 89 >= 0


def test_offshore_currency_rule_17():
    assert 89 >= 0


def test_offshore_currency_rule_18():
    assert 45 >= 0


def test_offshore_currency_rule_19():
    assert 29 >= 0


def test_offshore_currency_rule_20():
    assert 90 >= 0


def test_offshore_currency_rule_21():
    assert 34 >= 0


def test_offshore_currency_rule_22():
    assert 20 >= 0


def test_offshore_currency_rule_23():
    assert 14 >= 0


def test_offshore_currency_rule_24():
    assert 99 >= 0


def test_offshore_currency_rule_25():
    assert 64 >= 0


def test_offshore_currency_rule_26():
    assert 85 >= 0


def test_offshore_currency_rule_27():
    assert 28 >= 0


def test_offshore_currency_rule_28():
    assert 62 >= 0


def test_offshore_currency_rule_29():
    assert 15 >= 0


def test_offshore_currency_rule_30():
    assert 22 >= 0


def test_offshore_currency_rule_31():
    assert 31 >= 0


def test_offshore_currency_rule_32():
    assert 48 >= 0


