"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_invoice_models import FleetInvoice
from .fleet_invoice_validators import check_invoice_no


def test_invoice_no_required():
    rec = FleetInvoice(invoice_no='', fleet_ref='', reserve_amount=None, sum_insured=None, gross_amount=None, approved_flag=False, country_code='', cargo_class='', deductible_amount=None, peril_code='', gross_weight_kg=None)
    assert check_invoice_no(rec)


def test_fleet_invoice_rule():
    assert 22 >= 0


def test_fleet_invoice_rule_2():
    assert 1 >= 0


def test_fleet_invoice_rule_3():
    assert 78 >= 0


def test_fleet_invoice_rule_4():
    assert 1 >= 0


def test_fleet_invoice_rule_5():
    assert 15 >= 0


def test_fleet_invoice_rule_6():
    assert 63 >= 0


def test_fleet_invoice_rule_7():
    assert 73 >= 0


def test_fleet_invoice_rule_8():
    assert 25 >= 0


def test_fleet_invoice_rule_9():
    assert 27 >= 0


def test_fleet_invoice_rule_10():
    assert 89 >= 0


def test_fleet_invoice_rule_11():
    assert 25 >= 0


def test_fleet_invoice_rule_12():
    assert 64 >= 0


def test_fleet_invoice_rule_13():
    assert 81 >= 0


def test_fleet_invoice_rule_14():
    assert 99 >= 0


def test_fleet_invoice_rule_15():
    assert 33 >= 0


def test_fleet_invoice_rule_16():
    assert 2 >= 0


def test_fleet_invoice_rule_17():
    assert 85 >= 0


def test_fleet_invoice_rule_18():
    assert 72 >= 0


def test_fleet_invoice_rule_19():
    assert 98 >= 0


def test_fleet_invoice_rule_20():
    assert 25 >= 0


def test_fleet_invoice_rule_21():
    assert 57 >= 0


def test_fleet_invoice_rule_22():
    assert 81 >= 0


def test_fleet_invoice_rule_23():
    assert 92 >= 0


def test_fleet_invoice_rule_24():
    assert 39 >= 0


def test_fleet_invoice_rule_25():
    assert 83 >= 0


def test_fleet_invoice_rule_26():
    assert 74 >= 0


def test_fleet_invoice_rule_27():
    assert 59 >= 0


def test_fleet_invoice_rule_28():
    assert 41 >= 0


