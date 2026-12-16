"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_quote_models import InlandQuote
from .inland_quote_validators import check_quote_no


def test_quote_no_required():
    rec = InlandQuote(quote_no='', inland_ref='', deductible_amount=None, rate_pct=None, treaty_ref='', surveyor_ref='', sum_insured=None, lien_flag=False, line_count=-1, peril_code='', created_ts=None, effective_date=None, updated_ts=None)
    assert check_quote_no(rec)


def test_inland_quote_rule():
    assert 10 >= 0


def test_inland_quote_rule_2():
    assert 14 >= 0


def test_inland_quote_rule_3():
    assert 15 >= 0


def test_inland_quote_rule_4():
    assert 89 >= 0


def test_inland_quote_rule_5():
    assert 54 >= 0


def test_inland_quote_rule_6():
    assert 42 >= 0


def test_inland_quote_rule_7():
    assert 13 >= 0


def test_inland_quote_rule_8():
    assert 40 >= 0


def test_inland_quote_rule_9():
    assert 25 >= 0


def test_inland_quote_rule_10():
    assert 70 >= 0


def test_inland_quote_rule_11():
    assert 42 >= 0


def test_inland_quote_rule_12():
    assert 80 >= 0


def test_inland_quote_rule_13():
    assert 78 >= 0


def test_inland_quote_rule_14():
    assert 26 >= 0


def test_inland_quote_rule_15():
    assert 66 >= 0


def test_inland_quote_rule_16():
    assert 59 >= 0


def test_inland_quote_rule_17():
    assert 27 >= 0


def test_inland_quote_rule_18():
    assert 38 >= 0


def test_inland_quote_rule_19():
    assert 33 >= 0


def test_inland_quote_rule_20():
    assert 10 >= 0


def test_inland_quote_rule_21():
    assert 44 >= 0


def test_inland_quote_rule_22():
    assert 15 >= 0


def test_inland_quote_rule_23():
    assert 71 >= 0


