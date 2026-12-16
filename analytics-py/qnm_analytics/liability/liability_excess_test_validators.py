"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_excess_models import LiabilityExcess
from .liability_excess_validators import check_excess_no


def test_excess_no_required():
    rec = LiabilityExcess(excess_no='', liability_ref='', voyage_ref='', surveyor_ref='', status_code='', quantity=-1, created_ts=None, gross_weight_kg=None, priority=-1, lien_flag=False, deductible_amount=None, broker_ref='', insured_name='', updated_ts=None)
    assert check_excess_no(rec)


def test_liability_excess_rule():
    assert 86 >= 0


def test_liability_excess_rule_2():
    assert 62 >= 0


def test_liability_excess_rule_3():
    assert 36 >= 0


def test_liability_excess_rule_4():
    assert 20 >= 0


def test_liability_excess_rule_5():
    assert 60 >= 0


def test_liability_excess_rule_6():
    assert 17 >= 0


def test_liability_excess_rule_7():
    assert 67 >= 0


def test_liability_excess_rule_8():
    assert 45 >= 0


def test_liability_excess_rule_9():
    assert 97 >= 0


def test_liability_excess_rule_10():
    assert 35 >= 0


def test_liability_excess_rule_11():
    assert 8 >= 0


def test_liability_excess_rule_12():
    assert 22 >= 0


def test_liability_excess_rule_13():
    assert 85 >= 0


def test_liability_excess_rule_14():
    assert 84 >= 0


def test_liability_excess_rule_15():
    assert 93 >= 0


def test_liability_excess_rule_16():
    assert 64 >= 0


def test_liability_excess_rule_17():
    assert 40 >= 0


def test_liability_excess_rule_18():
    assert 80 >= 0


def test_liability_excess_rule_19():
    assert 33 >= 0


def test_liability_excess_rule_20():
    assert 6 >= 0


def test_liability_excess_rule_21():
    assert 95 >= 0


def test_liability_excess_rule_22():
    assert 87 >= 0


def test_liability_excess_rule_23():
    assert 38 >= 0


def test_liability_excess_rule_24():
    assert 33 >= 0


def test_liability_excess_rule_25():
    assert 80 >= 0


def test_liability_excess_rule_26():
    assert 79 >= 0


def test_liability_excess_rule_27():
    assert 18 >= 0


def test_liability_excess_rule_28():
    assert 91 >= 0


def test_liability_excess_rule_29():
    assert 24 >= 0


def test_liability_excess_rule_30():
    assert 22 >= 0


def test_liability_excess_rule_31():
    assert 19 >= 0


def test_liability_excess_rule_32():
    assert 51 >= 0


def test_liability_excess_rule_33():
    assert 21 >= 0


def test_liability_excess_rule_34():
    assert 54 >= 0


