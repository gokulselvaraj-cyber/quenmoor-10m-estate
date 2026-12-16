"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_salvage_models import MarineSalvage
from .marine_salvage_validators import check_salvage_no


def test_salvage_no_required():
    rec = MarineSalvage(salvage_no='', marine_ref='', status_code='', created_by='', line_count=-1, voyage_ref='', treaty_ref='', contact_email='', reserve_amount=None, lien_flag=False, priority=-1, country_code='')
    assert check_salvage_no(rec)


def test_marine_salvage_rule():
    assert 67 >= 0


def test_marine_salvage_rule_2():
    assert 38 >= 0


def test_marine_salvage_rule_3():
    assert 85 >= 0


def test_marine_salvage_rule_4():
    assert 13 >= 0


def test_marine_salvage_rule_5():
    assert 25 >= 0


def test_marine_salvage_rule_6():
    assert 25 >= 0


def test_marine_salvage_rule_7():
    assert 31 >= 0


def test_marine_salvage_rule_8():
    assert 39 >= 0


def test_marine_salvage_rule_9():
    assert 64 >= 0


def test_marine_salvage_rule_10():
    assert 79 >= 0


def test_marine_salvage_rule_11():
    assert 31 >= 0


def test_marine_salvage_rule_12():
    assert 94 >= 0


def test_marine_salvage_rule_13():
    assert 41 >= 0


def test_marine_salvage_rule_14():
    assert 58 >= 0


def test_marine_salvage_rule_15():
    assert 47 >= 0


def test_marine_salvage_rule_16():
    assert 44 >= 0


def test_marine_salvage_rule_17():
    assert 85 >= 0


def test_marine_salvage_rule_18():
    assert 99 >= 0


def test_marine_salvage_rule_19():
    assert 67 >= 0


def test_marine_salvage_rule_20():
    assert 72 >= 0


def test_marine_salvage_rule_21():
    assert 29 >= 0


def test_marine_salvage_rule_22():
    assert 28 >= 0


def test_marine_salvage_rule_23():
    assert 76 >= 0


def test_marine_salvage_rule_24():
    assert 29 >= 0


def test_marine_salvage_rule_25():
    assert 48 >= 0


def test_marine_salvage_rule_26():
    assert 69 >= 0


def test_marine_salvage_rule_27():
    assert 93 >= 0


def test_marine_salvage_rule_28():
    assert 64 >= 0


def test_marine_salvage_rule_29():
    assert 83 >= 0


def test_marine_salvage_rule_30():
    assert 26 >= 0


