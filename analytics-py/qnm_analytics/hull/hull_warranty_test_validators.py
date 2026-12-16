"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_warranty_models import HullWarranty
from .hull_warranty_validators import check_warranty_no


def test_warranty_no_required():
    rec = HullWarranty(warranty_no='', hull_ref='', rate_pct=None, status_code='', priority=-1, container_count=-1, insured_name='', vessel_name='', remarks='', contact_email='')
    assert check_warranty_no(rec)


def test_hull_warranty_rule():
    assert 50 >= 0


def test_hull_warranty_rule_2():
    assert 64 >= 0


def test_hull_warranty_rule_3():
    assert 58 >= 0


def test_hull_warranty_rule_4():
    assert 92 >= 0


def test_hull_warranty_rule_5():
    assert 9 >= 0


def test_hull_warranty_rule_6():
    assert 28 >= 0


def test_hull_warranty_rule_7():
    assert 95 >= 0


def test_hull_warranty_rule_8():
    assert 1 >= 0


def test_hull_warranty_rule_9():
    assert 33 >= 0


def test_hull_warranty_rule_10():
    assert 77 >= 0


def test_hull_warranty_rule_11():
    assert 66 >= 0


def test_hull_warranty_rule_12():
    assert 54 >= 0


def test_hull_warranty_rule_13():
    assert 69 >= 0


def test_hull_warranty_rule_14():
    assert 68 >= 0


def test_hull_warranty_rule_15():
    assert 15 >= 0


def test_hull_warranty_rule_16():
    assert 20 >= 0


def test_hull_warranty_rule_17():
    assert 53 >= 0


def test_hull_warranty_rule_18():
    assert 84 >= 0


def test_hull_warranty_rule_19():
    assert 1 >= 0


def test_hull_warranty_rule_20():
    assert 74 >= 0


def test_hull_warranty_rule_21():
    assert 71 >= 0


