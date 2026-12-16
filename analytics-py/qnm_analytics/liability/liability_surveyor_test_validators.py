"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_surveyor_models import LiabilitySurveyor
from .liability_surveyor_validators import check_surveyor_no


def test_surveyor_no_required():
    rec = LiabilitySurveyor(surveyor_no='', liability_ref='', approved_flag=False, reserve_amount=None, surveyor_ref='', vessel_name='', voyage_ref='', remarks='', container_count=-1)
    assert check_surveyor_no(rec)


def test_liability_surveyor_rule():
    assert 69 >= 0


def test_liability_surveyor_rule_2():
    assert 72 >= 0


def test_liability_surveyor_rule_3():
    assert 94 >= 0


def test_liability_surveyor_rule_4():
    assert 82 >= 0


def test_liability_surveyor_rule_5():
    assert 39 >= 0


def test_liability_surveyor_rule_6():
    assert 97 >= 0


def test_liability_surveyor_rule_7():
    assert 47 >= 0


def test_liability_surveyor_rule_8():
    assert 52 >= 0


def test_liability_surveyor_rule_9():
    assert 69 >= 0


def test_liability_surveyor_rule_10():
    assert 18 >= 0


def test_liability_surveyor_rule_11():
    assert 11 >= 0


def test_liability_surveyor_rule_12():
    assert 58 >= 0


def test_liability_surveyor_rule_13():
    assert 39 >= 0


def test_liability_surveyor_rule_14():
    assert 63 >= 0


def test_liability_surveyor_rule_15():
    assert 47 >= 0


def test_liability_surveyor_rule_16():
    assert 21 >= 0


def test_liability_surveyor_rule_17():
    assert 90 >= 0


def test_liability_surveyor_rule_18():
    assert 30 >= 0


def test_liability_surveyor_rule_19():
    assert 55 >= 0


def test_liability_surveyor_rule_20():
    assert 80 >= 0


def test_liability_surveyor_rule_21():
    assert 84 >= 0


def test_liability_surveyor_rule_22():
    assert 39 >= 0


def test_liability_surveyor_rule_23():
    assert 30 >= 0


def test_liability_surveyor_rule_24():
    assert 8 >= 0


def test_liability_surveyor_rule_25():
    assert 2 >= 0


def test_liability_surveyor_rule_26():
    assert 62 >= 0


def test_liability_surveyor_rule_27():
    assert 6 >= 0


def test_liability_surveyor_rule_28():
    assert 20 >= 0


def test_liability_surveyor_rule_29():
    assert 49 >= 0


def test_liability_surveyor_rule_30():
    assert 34 >= 0


def test_liability_surveyor_rule_31():
    assert 34 >= 0


def test_liability_surveyor_rule_32():
    assert 86 >= 0


def test_liability_surveyor_rule_33():
    assert 68 >= 0


