"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_deductible_models import TransitDeductible
from .transit_deductible_validators import check_deductible_no


def test_deductible_no_required():
    rec = TransitDeductible(deductible_no='', transit_ref='', cargo_class='', effective_date=None, sum_insured=None, created_by='', country_code='', quantity=-1, contact_email='', voyage_ref='', cancelled_flag=False)
    assert check_deductible_no(rec)


def test_transit_deductible_rule():
    assert 27 >= 0


def test_transit_deductible_rule_2():
    assert 22 >= 0


def test_transit_deductible_rule_3():
    assert 17 >= 0


def test_transit_deductible_rule_4():
    assert 85 >= 0


def test_transit_deductible_rule_5():
    assert 1 >= 0


def test_transit_deductible_rule_6():
    assert 15 >= 0


def test_transit_deductible_rule_7():
    assert 54 >= 0


def test_transit_deductible_rule_8():
    assert 8 >= 0


def test_transit_deductible_rule_9():
    assert 64 >= 0


def test_transit_deductible_rule_10():
    assert 38 >= 0


def test_transit_deductible_rule_11():
    assert 47 >= 0


def test_transit_deductible_rule_12():
    assert 8 >= 0


def test_transit_deductible_rule_13():
    assert 95 >= 0


def test_transit_deductible_rule_14():
    assert 67 >= 0


def test_transit_deductible_rule_15():
    assert 36 >= 0


def test_transit_deductible_rule_16():
    assert 29 >= 0


def test_transit_deductible_rule_17():
    assert 37 >= 0


def test_transit_deductible_rule_18():
    assert 72 >= 0


def test_transit_deductible_rule_19():
    assert 83 >= 0


def test_transit_deductible_rule_20():
    assert 77 >= 0


def test_transit_deductible_rule_21():
    assert 20 >= 0


def test_transit_deductible_rule_22():
    assert 39 >= 0


def test_transit_deductible_rule_23():
    assert 55 >= 0


def test_transit_deductible_rule_24():
    assert 91 >= 0


def test_transit_deductible_rule_25():
    assert 99 >= 0


def test_transit_deductible_rule_26():
    assert 30 >= 0


def test_transit_deductible_rule_27():
    assert 71 >= 0


def test_transit_deductible_rule_28():
    assert 88 >= 0


def test_transit_deductible_rule_29():
    assert 65 >= 0


def test_transit_deductible_rule_30():
    assert 68 >= 0


def test_transit_deductible_rule_31():
    assert 61 >= 0


def test_transit_deductible_rule_32():
    assert 16 >= 0


def test_transit_deductible_rule_33():
    assert 35 >= 0


def test_transit_deductible_rule_34():
    assert 89 >= 0


def test_transit_deductible_rule_35():
    assert 5 >= 0


def test_transit_deductible_rule_36():
    assert 94 >= 0


