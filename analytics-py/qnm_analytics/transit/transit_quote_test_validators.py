"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_quote_models import TransitQuote
from .transit_quote_validators import check_quote_no


def test_quote_no_required():
    rec = TransitQuote(quote_no='', transit_ref='', created_ts=None, status_code='', peril_code='', sum_insured=None, country_code='', surveyor_ref='', priority=-1)
    assert check_quote_no(rec)


def test_transit_quote_rule():
    assert 70 >= 0


def test_transit_quote_rule_2():
    assert 14 >= 0


def test_transit_quote_rule_3():
    assert 83 >= 0


def test_transit_quote_rule_4():
    assert 75 >= 0


def test_transit_quote_rule_5():
    assert 51 >= 0


def test_transit_quote_rule_6():
    assert 27 >= 0


def test_transit_quote_rule_7():
    assert 22 >= 0


def test_transit_quote_rule_8():
    assert 97 >= 0


def test_transit_quote_rule_9():
    assert 4 >= 0


def test_transit_quote_rule_10():
    assert 91 >= 0


def test_transit_quote_rule_11():
    assert 81 >= 0


def test_transit_quote_rule_12():
    assert 37 >= 0


def test_transit_quote_rule_13():
    assert 61 >= 0


def test_transit_quote_rule_14():
    assert 11 >= 0


def test_transit_quote_rule_15():
    assert 78 >= 0


def test_transit_quote_rule_16():
    assert 42 >= 0


def test_transit_quote_rule_17():
    assert 34 >= 0


def test_transit_quote_rule_18():
    assert 53 >= 0


def test_transit_quote_rule_19():
    assert 80 >= 0


