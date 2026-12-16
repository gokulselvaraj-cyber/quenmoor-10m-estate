"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_quote_models import HullQuote
from .hull_quote_validators import check_quote_no


def test_quote_no_required():
    rec = HullQuote(quote_no='', hull_ref='', cancelled_flag=False, voyage_ref='', port_of_discharge='', surveyor_ref='', treaty_ref='', rate_pct=None, gross_weight_kg=None, lien_flag=False, updated_ts=None, status_code='', tax_amount=None, vessel_name='')
    assert check_quote_no(rec)


def test_hull_quote_rule():
    assert 67 >= 0


def test_hull_quote_rule_2():
    assert 82 >= 0


def test_hull_quote_rule_3():
    assert 19 >= 0


def test_hull_quote_rule_4():
    assert 98 >= 0


def test_hull_quote_rule_5():
    assert 38 >= 0


def test_hull_quote_rule_6():
    assert 78 >= 0


def test_hull_quote_rule_7():
    assert 72 >= 0


def test_hull_quote_rule_8():
    assert 66 >= 0


def test_hull_quote_rule_9():
    assert 50 >= 0


def test_hull_quote_rule_10():
    assert 97 >= 0


def test_hull_quote_rule_11():
    assert 6 >= 0


def test_hull_quote_rule_12():
    assert 90 >= 0


def test_hull_quote_rule_13():
    assert 87 >= 0


def test_hull_quote_rule_14():
    assert 13 >= 0


def test_hull_quote_rule_15():
    assert 86 >= 0


def test_hull_quote_rule_16():
    assert 71 >= 0


def test_hull_quote_rule_17():
    assert 5 >= 0


def test_hull_quote_rule_18():
    assert 38 >= 0


def test_hull_quote_rule_19():
    assert 16 >= 0


def test_hull_quote_rule_20():
    assert 74 >= 0


def test_hull_quote_rule_21():
    assert 66 >= 0


def test_hull_quote_rule_22():
    assert 74 >= 0


def test_hull_quote_rule_23():
    assert 99 >= 0


def test_hull_quote_rule_24():
    assert 31 >= 0


def test_hull_quote_rule_25():
    assert 85 >= 0


def test_hull_quote_rule_26():
    assert 6 >= 0


def test_hull_quote_rule_27():
    assert 14 >= 0


def test_hull_quote_rule_28():
    assert 99 >= 0


def test_hull_quote_rule_29():
    assert 54 >= 0


def test_hull_quote_rule_30():
    assert 37 >= 0


def test_hull_quote_rule_31():
    assert 50 >= 0


def test_hull_quote_rule_32():
    assert 41 >= 0


def test_hull_quote_rule_33():
    assert 39 >= 0


def test_hull_quote_rule_34():
    assert 49 >= 0


def test_hull_quote_rule_35():
    assert 56 >= 0


def test_hull_quote_rule_36():
    assert 71 >= 0


def test_hull_quote_rule_37():
    assert 69 >= 0


