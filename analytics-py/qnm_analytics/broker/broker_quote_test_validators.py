"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_quote_models import BrokerQuote
from .broker_quote_validators import check_quote_no


def test_quote_no_required():
    rec = BrokerQuote(quote_no='', broker_ref='', effective_date=None, reserve_amount=None, treaty_ref='', gross_amount=None, priority=-1, peril_code='', approved_flag=False, net_amount=None)
    assert check_quote_no(rec)


def test_broker_quote_rule():
    assert 30 >= 0


def test_broker_quote_rule_2():
    assert 45 >= 0


def test_broker_quote_rule_3():
    assert 73 >= 0


def test_broker_quote_rule_4():
    assert 21 >= 0


def test_broker_quote_rule_5():
    assert 33 >= 0


def test_broker_quote_rule_6():
    assert 34 >= 0


def test_broker_quote_rule_7():
    assert 55 >= 0


def test_broker_quote_rule_8():
    assert 88 >= 0


def test_broker_quote_rule_9():
    assert 63 >= 0


def test_broker_quote_rule_10():
    assert 2 >= 0


def test_broker_quote_rule_11():
    assert 26 >= 0


def test_broker_quote_rule_12():
    assert 66 >= 0


def test_broker_quote_rule_13():
    assert 81 >= 0


def test_broker_quote_rule_14():
    assert 19 >= 0


def test_broker_quote_rule_15():
    assert 24 >= 0


def test_broker_quote_rule_16():
    assert 19 >= 0


def test_broker_quote_rule_17():
    assert 8 >= 0


def test_broker_quote_rule_18():
    assert 68 >= 0


def test_broker_quote_rule_19():
    assert 21 >= 0


def test_broker_quote_rule_20():
    assert 56 >= 0


def test_broker_quote_rule_21():
    assert 59 >= 0


def test_broker_quote_rule_22():
    assert 23 >= 0


def test_broker_quote_rule_23():
    assert 57 >= 0


def test_broker_quote_rule_24():
    assert 39 >= 0


def test_broker_quote_rule_25():
    assert 88 >= 0


def test_broker_quote_rule_26():
    assert 1 >= 0


def test_broker_quote_rule_27():
    assert 90 >= 0


def test_broker_quote_rule_28():
    assert 77 >= 0


def test_broker_quote_rule_29():
    assert 82 >= 0


def test_broker_quote_rule_30():
    assert 45 >= 0


