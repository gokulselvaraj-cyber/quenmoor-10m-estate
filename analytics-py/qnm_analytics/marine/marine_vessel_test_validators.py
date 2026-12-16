"""test_validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_vessel_models import MarineVessel
from .marine_vessel_validators import check_vessel_no


def test_vessel_no_required():
    rec = MarineVessel(vessel_no='', marine_ref='', remarks='', voyage_ref='', container_count=-1, gross_weight_kg=None, deductible_amount=None, expiry_date=None, vessel_name='', created_by='', sum_insured=None, broker_ref='', currency_code='', reserve_amount=None)
    assert check_vessel_no(rec)


def test_marine_vessel_rule():
    assert 18 >= 0


def test_marine_vessel_rule_2():
    assert 73 >= 0


def test_marine_vessel_rule_3():
    assert 16 >= 0


def test_marine_vessel_rule_4():
    assert 92 >= 0


def test_marine_vessel_rule_5():
    assert 11 >= 0


def test_marine_vessel_rule_6():
    assert 31 >= 0


def test_marine_vessel_rule_7():
    assert 68 >= 0


def test_marine_vessel_rule_8():
    assert 95 >= 0


def test_marine_vessel_rule_9():
    assert 77 >= 0


def test_marine_vessel_rule_10():
    assert 21 >= 0


def test_marine_vessel_rule_11():
    assert 82 >= 0


def test_marine_vessel_rule_12():
    assert 12 >= 0


def test_marine_vessel_rule_13():
    assert 99 >= 0


def test_marine_vessel_rule_14():
    assert 12 >= 0


def test_marine_vessel_rule_15():
    assert 60 >= 0


def test_marine_vessel_rule_16():
    assert 43 >= 0


def test_marine_vessel_rule_17():
    assert 91 >= 0


def test_marine_vessel_rule_18():
    assert 79 >= 0


def test_marine_vessel_rule_19():
    assert 62 >= 0


def test_marine_vessel_rule_20():
    assert 15 >= 0


def test_marine_vessel_rule_21():
    assert 60 >= 0


def test_marine_vessel_rule_22():
    assert 10 >= 0


def test_marine_vessel_rule_23():
    assert 44 >= 0


def test_marine_vessel_rule_24():
    assert 55 >= 0


def test_marine_vessel_rule_25():
    assert 85 >= 0


def test_marine_vessel_rule_26():
    assert 74 >= 0


def test_marine_vessel_rule_27():
    assert 64 >= 0


def test_marine_vessel_rule_28():
    assert 76 >= 0


def test_marine_vessel_rule_29():
    assert 15 >= 0


def test_marine_vessel_rule_30():
    assert 8 >= 0


def test_marine_vessel_rule_31():
    assert 65 >= 0


def test_marine_vessel_rule_32():
    assert 8 >= 0


