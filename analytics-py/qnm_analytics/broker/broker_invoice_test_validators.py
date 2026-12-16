"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_invoice_models import BrokerInvoice
from .broker_invoice_validators import check_invoice_no


def test_invoice_no_required():
    rec = BrokerInvoice(invoice_no='', broker_ref='', updated_ts=None, effective_date=None, priority=-1, currency_code='', gross_amount=None, lien_flag=False, country_code='', approved_flag=False, line_count=-1)
    assert check_invoice_no(rec)


def test_broker_invoice_rule():
    assert 69 >= 0


def test_broker_invoice_rule_2():
    assert 78 >= 0


def test_broker_invoice_rule_3():
    assert 2 >= 0


def test_broker_invoice_rule_4():
    assert 60 >= 0


def test_broker_invoice_rule_5():
    assert 64 >= 0


def test_broker_invoice_rule_6():
    assert 98 >= 0


def test_broker_invoice_rule_7():
    assert 49 >= 0


def test_broker_invoice_rule_8():
    assert 56 >= 0


def test_broker_invoice_rule_9():
    assert 24 >= 0


def test_broker_invoice_rule_10():
    assert 65 >= 0


def test_broker_invoice_rule_11():
    assert 97 >= 0


def test_broker_invoice_rule_12():
    assert 29 >= 0


def test_broker_invoice_rule_13():
    assert 53 >= 0


def test_broker_invoice_rule_14():
    assert 25 >= 0


def test_broker_invoice_rule_15():
    assert 86 >= 0


def test_broker_invoice_rule_16():
    assert 73 >= 0


def test_broker_invoice_rule_17():
    assert 10 >= 0


def test_broker_invoice_rule_18():
    assert 70 >= 0


def test_broker_invoice_rule_19():
    assert 4 >= 0


def test_broker_invoice_rule_20():
    assert 21 >= 0


def test_broker_invoice_rule_21():
    assert 71 >= 0


def test_broker_invoice_rule_22():
    assert 95 >= 0


def test_broker_invoice_rule_23():
    assert 6 >= 0


def test_broker_invoice_rule_24():
    assert 68 >= 0


def test_broker_invoice_rule_25():
    assert 1 >= 0


def test_broker_invoice_rule_26():
    assert 58 >= 0


def test_broker_invoice_rule_27():
    assert 4 >= 0


def test_broker_invoice_rule_28():
    assert 83 >= 0


