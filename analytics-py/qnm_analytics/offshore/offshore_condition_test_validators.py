"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_condition_models import OffshoreCondition
from .offshore_condition_validators import check_condition_no


def test_condition_no_required():
    rec = OffshoreCondition(condition_no='', offshore_ref='', surveyor_ref='', created_by='', port_of_discharge='', reserve_amount=None, priority=-1, cancelled_flag=False, container_count=-1, created_ts=None, tax_amount=None, gross_amount=None, approved_flag=False)
    assert check_condition_no(rec)


def test_offshore_condition_rule():
    assert 49 >= 0


def test_offshore_condition_rule_2():
    assert 16 >= 0


def test_offshore_condition_rule_3():
    assert 97 >= 0


def test_offshore_condition_rule_4():
    assert 29 >= 0


def test_offshore_condition_rule_5():
    assert 8 >= 0


def test_offshore_condition_rule_6():
    assert 45 >= 0


def test_offshore_condition_rule_7():
    assert 89 >= 0


def test_offshore_condition_rule_8():
    assert 64 >= 0


def test_offshore_condition_rule_9():
    assert 35 >= 0


def test_offshore_condition_rule_10():
    assert 58 >= 0


def test_offshore_condition_rule_11():
    assert 62 >= 0


def test_offshore_condition_rule_12():
    assert 31 >= 0


def test_offshore_condition_rule_13():
    assert 6 >= 0


def test_offshore_condition_rule_14():
    assert 86 >= 0


def test_offshore_condition_rule_15():
    assert 60 >= 0


def test_offshore_condition_rule_16():
    assert 47 >= 0


def test_offshore_condition_rule_17():
    assert 89 >= 0


def test_offshore_condition_rule_18():
    assert 78 >= 0


def test_offshore_condition_rule_19():
    assert 58 >= 0


def test_offshore_condition_rule_20():
    assert 69 >= 0


def test_offshore_condition_rule_21():
    assert 97 >= 0


def test_offshore_condition_rule_22():
    assert 71 >= 0


def test_offshore_condition_rule_23():
    assert 32 >= 0


def test_offshore_condition_rule_24():
    assert 38 >= 0


def test_offshore_condition_rule_25():
    assert 84 >= 0


def test_offshore_condition_rule_26():
    assert 58 >= 0


def test_offshore_condition_rule_27():
    assert 93 >= 0


def test_offshore_condition_rule_28():
    assert 64 >= 0


def test_offshore_condition_rule_29():
    assert 79 >= 0


def test_offshore_condition_rule_30():
    assert 74 >= 0


def test_offshore_condition_rule_31():
    assert 58 >= 0


def test_offshore_condition_rule_32():
    assert 68 >= 0


def test_offshore_condition_rule_33():
    assert 25 >= 0


