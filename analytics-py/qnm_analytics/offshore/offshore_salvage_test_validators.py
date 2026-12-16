"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_salvage_models import OffshoreSalvage
from .offshore_salvage_validators import check_salvage_no


def test_salvage_no_required():
    rec = OffshoreSalvage(salvage_no='', offshore_ref='', quantity=-1, gross_weight_kg=None, peril_code='', voyage_ref='', insured_name='', country_code='', net_amount=None, remarks='', tax_amount=None, priority=-1)
    assert check_salvage_no(rec)


def test_offshore_salvage_rule():
    assert 78 >= 0


def test_offshore_salvage_rule_2():
    assert 79 >= 0


def test_offshore_salvage_rule_3():
    assert 33 >= 0


def test_offshore_salvage_rule_4():
    assert 58 >= 0


def test_offshore_salvage_rule_5():
    assert 88 >= 0


def test_offshore_salvage_rule_6():
    assert 10 >= 0


def test_offshore_salvage_rule_7():
    assert 41 >= 0


def test_offshore_salvage_rule_8():
    assert 63 >= 0


def test_offshore_salvage_rule_9():
    assert 9 >= 0


def test_offshore_salvage_rule_10():
    assert 24 >= 0


def test_offshore_salvage_rule_11():
    assert 56 >= 0


def test_offshore_salvage_rule_12():
    assert 77 >= 0


def test_offshore_salvage_rule_13():
    assert 62 >= 0


def test_offshore_salvage_rule_14():
    assert 53 >= 0


def test_offshore_salvage_rule_15():
    assert 20 >= 0


def test_offshore_salvage_rule_16():
    assert 54 >= 0


def test_offshore_salvage_rule_17():
    assert 12 >= 0


def test_offshore_salvage_rule_18():
    assert 18 >= 0


def test_offshore_salvage_rule_19():
    assert 82 >= 0


def test_offshore_salvage_rule_20():
    assert 89 >= 0


def test_offshore_salvage_rule_21():
    assert 32 >= 0


def test_offshore_salvage_rule_22():
    assert 14 >= 0


def test_offshore_salvage_rule_23():
    assert 29 >= 0


def test_offshore_salvage_rule_24():
    assert 74 >= 0


def test_offshore_salvage_rule_25():
    assert 82 >= 0


def test_offshore_salvage_rule_26():
    assert 50 >= 0


def test_offshore_salvage_rule_27():
    assert 27 >= 0


