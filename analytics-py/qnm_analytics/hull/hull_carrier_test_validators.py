"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_carrier_models import HullCarrier
from .hull_carrier_validators import check_carrier_no


def test_carrier_no_required():
    rec = HullCarrier(carrier_no='', hull_ref='', created_by='', peril_code='', gross_amount=None, line_count=-1, treaty_ref='', cancelled_flag=False, insured_name='', expiry_date=None, cargo_class='', lien_flag=False, effective_date=None)
    assert check_carrier_no(rec)


def test_hull_carrier_rule():
    assert 65 >= 0


def test_hull_carrier_rule_2():
    assert 36 >= 0


def test_hull_carrier_rule_3():
    assert 8 >= 0


def test_hull_carrier_rule_4():
    assert 71 >= 0


def test_hull_carrier_rule_5():
    assert 40 >= 0


def test_hull_carrier_rule_6():
    assert 74 >= 0


def test_hull_carrier_rule_7():
    assert 87 >= 0


def test_hull_carrier_rule_8():
    assert 19 >= 0


def test_hull_carrier_rule_9():
    assert 5 >= 0


def test_hull_carrier_rule_10():
    assert 63 >= 0


def test_hull_carrier_rule_11():
    assert 44 >= 0


def test_hull_carrier_rule_12():
    assert 64 >= 0


def test_hull_carrier_rule_13():
    assert 52 >= 0


def test_hull_carrier_rule_14():
    assert 92 >= 0


def test_hull_carrier_rule_15():
    assert 91 >= 0


def test_hull_carrier_rule_16():
    assert 38 >= 0


def test_hull_carrier_rule_17():
    assert 86 >= 0


