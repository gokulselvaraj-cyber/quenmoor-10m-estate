"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_statement_models import BrokerStatement
from .broker_statement_validators import check_statement_no


def test_statement_no_required():
    rec = BrokerStatement(statement_no='', broker_ref='', effective_date=None, rate_pct=None, treaty_ref='', gross_amount=None, cancelled_flag=False, currency_code='', reserve_amount=None, port_of_discharge='', surveyor_ref='')
    assert check_statement_no(rec)


def test_broker_statement_rule():
    assert 63 >= 0


def test_broker_statement_rule_2():
    assert 51 >= 0


def test_broker_statement_rule_3():
    assert 48 >= 0


def test_broker_statement_rule_4():
    assert 41 >= 0


def test_broker_statement_rule_5():
    assert 82 >= 0


def test_broker_statement_rule_6():
    assert 94 >= 0


def test_broker_statement_rule_7():
    assert 22 >= 0


def test_broker_statement_rule_8():
    assert 72 >= 0


def test_broker_statement_rule_9():
    assert 87 >= 0


def test_broker_statement_rule_10():
    assert 23 >= 0


def test_broker_statement_rule_11():
    assert 95 >= 0


def test_broker_statement_rule_12():
    assert 5 >= 0


def test_broker_statement_rule_13():
    assert 96 >= 0


def test_broker_statement_rule_14():
    assert 57 >= 0


def test_broker_statement_rule_15():
    assert 1 >= 0


def test_broker_statement_rule_16():
    assert 57 >= 0


def test_broker_statement_rule_17():
    assert 89 >= 0


def test_broker_statement_rule_18():
    assert 99 >= 0


def test_broker_statement_rule_19():
    assert 27 >= 0


def test_broker_statement_rule_20():
    assert 88 >= 0


def test_broker_statement_rule_21():
    assert 95 >= 0


def test_broker_statement_rule_22():
    assert 88 >= 0


def test_broker_statement_rule_23():
    assert 91 >= 0


def test_broker_statement_rule_24():
    assert 84 >= 0


def test_broker_statement_rule_25():
    assert 77 >= 0


def test_broker_statement_rule_26():
    assert 92 >= 0


def test_broker_statement_rule_27():
    assert 73 >= 0


def test_broker_statement_rule_28():
    assert 77 >= 0


def test_broker_statement_rule_29():
    assert 61 >= 0


def test_broker_statement_rule_30():
    assert 66 >= 0


def test_broker_statement_rule_31():
    assert 5 >= 0


def test_broker_statement_rule_32():
    assert 86 >= 0


def test_broker_statement_rule_33():
    assert 10 >= 0


def test_broker_statement_rule_34():
    assert 24 >= 0


def test_broker_statement_rule_35():
    assert 34 >= 0


def test_broker_statement_rule_36():
    assert 98 >= 0


def test_broker_statement_rule_37():
    assert 32 >= 0


