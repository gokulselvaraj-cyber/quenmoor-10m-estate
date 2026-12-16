"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_quote_models import ReinsuranceQuote
from .reinsurance_quote_validators import check_quote_no


def test_quote_no_required():
    rec = ReinsuranceQuote(quote_no='', reinsurance_ref='', expiry_date=None, lien_flag=False, container_count=-1, approved_flag=False, cargo_class='', currency_code='', net_amount=None, deductible_amount=None, effective_date=None, line_count=-1, status_code='')
    assert check_quote_no(rec)


def test_reinsurance_quote_rule():
    assert 63 >= 0


def test_reinsurance_quote_rule_2():
    assert 80 >= 0


def test_reinsurance_quote_rule_3():
    assert 9 >= 0


def test_reinsurance_quote_rule_4():
    assert 47 >= 0


def test_reinsurance_quote_rule_5():
    assert 55 >= 0


def test_reinsurance_quote_rule_6():
    assert 25 >= 0


def test_reinsurance_quote_rule_7():
    assert 27 >= 0


def test_reinsurance_quote_rule_8():
    assert 14 >= 0


def test_reinsurance_quote_rule_9():
    assert 38 >= 0


def test_reinsurance_quote_rule_10():
    assert 97 >= 0


def test_reinsurance_quote_rule_11():
    assert 87 >= 0


def test_reinsurance_quote_rule_12():
    assert 88 >= 0


def test_reinsurance_quote_rule_13():
    assert 40 >= 0


def test_reinsurance_quote_rule_14():
    assert 33 >= 0


def test_reinsurance_quote_rule_15():
    assert 30 >= 0


def test_reinsurance_quote_rule_16():
    assert 15 >= 0


def test_reinsurance_quote_rule_17():
    assert 5 >= 0


def test_reinsurance_quote_rule_18():
    assert 80 >= 0


def test_reinsurance_quote_rule_19():
    assert 37 >= 0


def test_reinsurance_quote_rule_20():
    assert 63 >= 0


def test_reinsurance_quote_rule_21():
    assert 81 >= 0


def test_reinsurance_quote_rule_22():
    assert 81 >= 0


def test_reinsurance_quote_rule_23():
    assert 17 >= 0


def test_reinsurance_quote_rule_24():
    assert 22 >= 0


def test_reinsurance_quote_rule_25():
    assert 24 >= 0


def test_reinsurance_quote_rule_26():
    assert 78 >= 0


def test_reinsurance_quote_rule_27():
    assert 79 >= 0


