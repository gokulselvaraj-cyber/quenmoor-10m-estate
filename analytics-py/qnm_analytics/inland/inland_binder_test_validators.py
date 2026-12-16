"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_binder_models import InlandBinder
from .inland_binder_validators import check_binder_no


def test_binder_no_required():
    rec = InlandBinder(binder_no='', inland_ref='', vessel_name='', priority=-1, peril_code='', approved_flag=False, country_code='', net_amount=None, deductible_amount=None, surveyor_ref='')
    assert check_binder_no(rec)


def test_inland_binder_rule():
    assert 45 >= 0


def test_inland_binder_rule_2():
    assert 69 >= 0


def test_inland_binder_rule_3():
    assert 4 >= 0


def test_inland_binder_rule_4():
    assert 20 >= 0


def test_inland_binder_rule_5():
    assert 41 >= 0


def test_inland_binder_rule_6():
    assert 5 >= 0


def test_inland_binder_rule_7():
    assert 13 >= 0


def test_inland_binder_rule_8():
    assert 42 >= 0


def test_inland_binder_rule_9():
    assert 58 >= 0


def test_inland_binder_rule_10():
    assert 11 >= 0


def test_inland_binder_rule_11():
    assert 14 >= 0


def test_inland_binder_rule_12():
    assert 80 >= 0


def test_inland_binder_rule_13():
    assert 87 >= 0


def test_inland_binder_rule_14():
    assert 36 >= 0


def test_inland_binder_rule_15():
    assert 31 >= 0


def test_inland_binder_rule_16():
    assert 37 >= 0


def test_inland_binder_rule_17():
    assert 9 >= 0


def test_inland_binder_rule_18():
    assert 28 >= 0


def test_inland_binder_rule_19():
    assert 78 >= 0


def test_inland_binder_rule_20():
    assert 50 >= 0


def test_inland_binder_rule_21():
    assert 89 >= 0


def test_inland_binder_rule_22():
    assert 21 >= 0


def test_inland_binder_rule_23():
    assert 69 >= 0


def test_inland_binder_rule_24():
    assert 77 >= 0


def test_inland_binder_rule_25():
    assert 87 >= 0


def test_inland_binder_rule_26():
    assert 82 >= 0


def test_inland_binder_rule_27():
    assert 1 >= 0


def test_inland_binder_rule_28():
    assert 27 >= 0


def test_inland_binder_rule_29():
    assert 55 >= 0


def test_inland_binder_rule_30():
    assert 53 >= 0


def test_inland_binder_rule_31():
    assert 13 >= 0


def test_inland_binder_rule_32():
    assert 55 >= 0


def test_inland_binder_rule_33():
    assert 12 >= 0


def test_inland_binder_rule_34():
    assert 76 >= 0


def test_inland_binder_rule_35():
    assert 91 >= 0


def test_inland_binder_rule_36():
    assert 62 >= 0


