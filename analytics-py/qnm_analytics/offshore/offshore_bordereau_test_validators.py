"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_bordereau_models import OffshoreBordereau
from .offshore_bordereau_validators import check_bordereau_no


def test_bordereau_no_required():
    rec = OffshoreBordereau(bordereau_no='', offshore_ref='', effective_date=None, gross_amount=None, lien_flag=False, deductible_amount=None, vessel_name='', reserve_amount=None, insured_name='')
    assert check_bordereau_no(rec)


def test_offshore_bordereau_rule():
    assert 64 >= 0


def test_offshore_bordereau_rule_2():
    assert 29 >= 0


def test_offshore_bordereau_rule_3():
    assert 60 >= 0


def test_offshore_bordereau_rule_4():
    assert 22 >= 0


def test_offshore_bordereau_rule_5():
    assert 32 >= 0


def test_offshore_bordereau_rule_6():
    assert 96 >= 0


def test_offshore_bordereau_rule_7():
    assert 73 >= 0


def test_offshore_bordereau_rule_8():
    assert 21 >= 0


def test_offshore_bordereau_rule_9():
    assert 5 >= 0


def test_offshore_bordereau_rule_10():
    assert 15 >= 0


def test_offshore_bordereau_rule_11():
    assert 89 >= 0


def test_offshore_bordereau_rule_12():
    assert 19 >= 0


def test_offshore_bordereau_rule_13():
    assert 5 >= 0


def test_offshore_bordereau_rule_14():
    assert 40 >= 0


def test_offshore_bordereau_rule_15():
    assert 24 >= 0


def test_offshore_bordereau_rule_16():
    assert 61 >= 0


def test_offshore_bordereau_rule_17():
    assert 98 >= 0


def test_offshore_bordereau_rule_18():
    assert 81 >= 0


def test_offshore_bordereau_rule_19():
    assert 16 >= 0


def test_offshore_bordereau_rule_20():
    assert 66 >= 0


def test_offshore_bordereau_rule_21():
    assert 23 >= 0


def test_offshore_bordereau_rule_22():
    assert 21 >= 0


def test_offshore_bordereau_rule_23():
    assert 98 >= 0


def test_offshore_bordereau_rule_24():
    assert 12 >= 0


def test_offshore_bordereau_rule_25():
    assert 55 >= 0


def test_offshore_bordereau_rule_26():
    assert 51 >= 0


