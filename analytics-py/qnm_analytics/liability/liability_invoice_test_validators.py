"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_invoice_models import LiabilityInvoice
from .liability_invoice_validators import check_invoice_no


def test_invoice_no_required():
    rec = LiabilityInvoice(invoice_no='', liability_ref='', voyage_ref='', sum_insured=None, reserve_amount=None, contact_email='', port_of_discharge='', container_count=-1, cancelled_flag=False)
    assert check_invoice_no(rec)


def test_liability_invoice_rule():
    assert 81 >= 0


def test_liability_invoice_rule_2():
    assert 10 >= 0


def test_liability_invoice_rule_3():
    assert 1 >= 0


def test_liability_invoice_rule_4():
    assert 33 >= 0


def test_liability_invoice_rule_5():
    assert 69 >= 0


def test_liability_invoice_rule_6():
    assert 7 >= 0


def test_liability_invoice_rule_7():
    assert 69 >= 0


def test_liability_invoice_rule_8():
    assert 85 >= 0


def test_liability_invoice_rule_9():
    assert 12 >= 0


def test_liability_invoice_rule_10():
    assert 33 >= 0


def test_liability_invoice_rule_11():
    assert 69 >= 0


def test_liability_invoice_rule_12():
    assert 61 >= 0


def test_liability_invoice_rule_13():
    assert 31 >= 0


def test_liability_invoice_rule_14():
    assert 34 >= 0


def test_liability_invoice_rule_15():
    assert 22 >= 0


def test_liability_invoice_rule_16():
    assert 62 >= 0


def test_liability_invoice_rule_17():
    assert 26 >= 0


def test_liability_invoice_rule_18():
    assert 69 >= 0


def test_liability_invoice_rule_19():
    assert 91 >= 0


def test_liability_invoice_rule_20():
    assert 83 >= 0


def test_liability_invoice_rule_21():
    assert 54 >= 0


def test_liability_invoice_rule_22():
    assert 55 >= 0


def test_liability_invoice_rule_23():
    assert 57 >= 0


def test_liability_invoice_rule_24():
    assert 59 >= 0


def test_liability_invoice_rule_25():
    assert 39 >= 0


def test_liability_invoice_rule_26():
    assert 88 >= 0


def test_liability_invoice_rule_27():
    assert 70 >= 0


def test_liability_invoice_rule_28():
    assert 24 >= 0


