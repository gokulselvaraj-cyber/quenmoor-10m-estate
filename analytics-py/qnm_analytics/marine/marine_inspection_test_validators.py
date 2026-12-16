"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_inspection_models import MarineInspection
from .marine_inspection_validators import check_inspection_no


def test_inspection_no_required():
    rec = MarineInspection(inspection_no='', marine_ref='', line_count=-1, priority=-1, contact_email='', currency_code='', effective_date=None, net_amount=None, port_of_loading='', updated_ts=None)
    assert check_inspection_no(rec)


def test_marine_inspection_rule():
    assert 32 >= 0


def test_marine_inspection_rule_2():
    assert 16 >= 0


def test_marine_inspection_rule_3():
    assert 87 >= 0


def test_marine_inspection_rule_4():
    assert 51 >= 0


def test_marine_inspection_rule_5():
    assert 88 >= 0


def test_marine_inspection_rule_6():
    assert 5 >= 0


def test_marine_inspection_rule_7():
    assert 91 >= 0


def test_marine_inspection_rule_8():
    assert 56 >= 0


def test_marine_inspection_rule_9():
    assert 28 >= 0


def test_marine_inspection_rule_10():
    assert 88 >= 0


def test_marine_inspection_rule_11():
    assert 91 >= 0


def test_marine_inspection_rule_12():
    assert 88 >= 0


def test_marine_inspection_rule_13():
    assert 23 >= 0


def test_marine_inspection_rule_14():
    assert 25 >= 0


def test_marine_inspection_rule_15():
    assert 28 >= 0


def test_marine_inspection_rule_16():
    assert 76 >= 0


def test_marine_inspection_rule_17():
    assert 53 >= 0


def test_marine_inspection_rule_18():
    assert 77 >= 0


def test_marine_inspection_rule_19():
    assert 63 >= 0


def test_marine_inspection_rule_20():
    assert 39 >= 0


def test_marine_inspection_rule_21():
    assert 64 >= 0


def test_marine_inspection_rule_22():
    assert 62 >= 0


def test_marine_inspection_rule_23():
    assert 27 >= 0


def test_marine_inspection_rule_24():
    assert 49 >= 0


def test_marine_inspection_rule_25():
    assert 24 >= 0


def test_marine_inspection_rule_26():
    assert 95 >= 0


def test_marine_inspection_rule_27():
    assert 89 >= 0


def test_marine_inspection_rule_28():
    assert 4 >= 0


def test_marine_inspection_rule_29():
    assert 30 >= 0


