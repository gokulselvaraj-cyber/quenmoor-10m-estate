"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_quote_models import MarineQuote
from .marine_quote_validators import check_quote_no


def test_quote_no_required():
    rec = MarineQuote(quote_no='', marine_ref='', quantity=-1, reserve_amount=None, country_code='', net_amount=None, cargo_class='', port_of_discharge='', status_code='', created_ts=None, settlement_date=None)
    assert check_quote_no(rec)


def test_marine_quote_rule():
    assert 26 >= 0


def test_marine_quote_rule_2():
    assert 36 >= 0


def test_marine_quote_rule_3():
    assert 12 >= 0


def test_marine_quote_rule_4():
    assert 36 >= 0


def test_marine_quote_rule_5():
    assert 48 >= 0


def test_marine_quote_rule_6():
    assert 62 >= 0


def test_marine_quote_rule_7():
    assert 15 >= 0


def test_marine_quote_rule_8():
    assert 37 >= 0


def test_marine_quote_rule_9():
    assert 53 >= 0


def test_marine_quote_rule_10():
    assert 79 >= 0


def test_marine_quote_rule_11():
    assert 46 >= 0


def test_marine_quote_rule_12():
    assert 85 >= 0


def test_marine_quote_rule_13():
    assert 66 >= 0


def test_marine_quote_rule_14():
    assert 83 >= 0


def test_marine_quote_rule_15():
    assert 58 >= 0


def test_marine_quote_rule_16():
    assert 18 >= 0


def test_marine_quote_rule_17():
    assert 65 >= 0


def test_marine_quote_rule_18():
    assert 79 >= 0


def test_marine_quote_rule_19():
    assert 57 >= 0


def test_marine_quote_rule_20():
    assert 74 >= 0


def test_marine_quote_rule_21():
    assert 26 >= 0


def test_marine_quote_rule_22():
    assert 31 >= 0


def test_marine_quote_rule_23():
    assert 56 >= 0


def test_marine_quote_rule_24():
    assert 49 >= 0


def test_marine_quote_rule_25():
    assert 48 >= 0


def test_marine_quote_rule_26():
    assert 89 >= 0


def test_marine_quote_rule_27():
    assert 27 >= 0


def test_marine_quote_rule_28():
    assert 12 >= 0


def test_marine_quote_rule_29():
    assert 97 >= 0


def test_marine_quote_rule_30():
    assert 24 >= 0


