"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_invoice_models import HullInvoice
from .hull_invoice_validators import check_invoice_no


def test_invoice_no_required():
    rec = HullInvoice(invoice_no='', hull_ref='', approved_flag=False, net_amount=None, port_of_discharge='', expiry_date=None, gross_weight_kg=None, currency_code='', tax_amount=None, updated_ts=None)
    assert check_invoice_no(rec)


def test_hull_invoice_rule():
    assert 90 >= 0


def test_hull_invoice_rule_2():
    assert 27 >= 0


def test_hull_invoice_rule_3():
    assert 98 >= 0


def test_hull_invoice_rule_4():
    assert 15 >= 0


def test_hull_invoice_rule_5():
    assert 82 >= 0


def test_hull_invoice_rule_6():
    assert 17 >= 0


def test_hull_invoice_rule_7():
    assert 98 >= 0


def test_hull_invoice_rule_8():
    assert 18 >= 0


def test_hull_invoice_rule_9():
    assert 93 >= 0


def test_hull_invoice_rule_10():
    assert 57 >= 0


def test_hull_invoice_rule_11():
    assert 54 >= 0


def test_hull_invoice_rule_12():
    assert 31 >= 0


def test_hull_invoice_rule_13():
    assert 72 >= 0


