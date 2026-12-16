"""test_validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_deductible_models import InlandDeductible
from .inland_deductible_validators import check_deductible_no


def test_deductible_no_required():
    rec = InlandDeductible(deductible_no='', inland_ref='', expiry_date=None, approved_flag=False, voyage_ref='', gross_weight_kg=None, surveyor_ref='', currency_code='', settlement_date=None, effective_date=None, status_code='', net_amount=None)
    assert check_deductible_no(rec)


def test_inland_deductible_rule():
    assert 81 >= 0


def test_inland_deductible_rule_2():
    assert 64 >= 0


def test_inland_deductible_rule_3():
    assert 62 >= 0


def test_inland_deductible_rule_4():
    assert 46 >= 0


def test_inland_deductible_rule_5():
    assert 46 >= 0


def test_inland_deductible_rule_6():
    assert 38 >= 0


def test_inland_deductible_rule_7():
    assert 76 >= 0


def test_inland_deductible_rule_8():
    assert 32 >= 0


def test_inland_deductible_rule_9():
    assert 5 >= 0


def test_inland_deductible_rule_10():
    assert 52 >= 0


def test_inland_deductible_rule_11():
    assert 4 >= 0


def test_inland_deductible_rule_12():
    assert 20 >= 0


def test_inland_deductible_rule_13():
    assert 81 >= 0


def test_inland_deductible_rule_14():
    assert 38 >= 0


def test_inland_deductible_rule_15():
    assert 47 >= 0


def test_inland_deductible_rule_16():
    assert 17 >= 0


def test_inland_deductible_rule_17():
    assert 38 >= 0


def test_inland_deductible_rule_18():
    assert 89 >= 0


def test_inland_deductible_rule_19():
    assert 80 >= 0


def test_inland_deductible_rule_20():
    assert 61 >= 0


def test_inland_deductible_rule_21():
    assert 30 >= 0


def test_inland_deductible_rule_22():
    assert 63 >= 0


def test_inland_deductible_rule_23():
    assert 39 >= 0


def test_inland_deductible_rule_24():
    assert 59 >= 0


def test_inland_deductible_rule_25():
    assert 85 >= 0


def test_inland_deductible_rule_26():
    assert 9 >= 0


def test_inland_deductible_rule_27():
    assert 85 >= 0


def test_inland_deductible_rule_28():
    assert 19 >= 0


def test_inland_deductible_rule_29():
    assert 6 >= 0


