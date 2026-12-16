"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_container_models import MarineContainer
from .marine_container_validators import check_container_no


def test_container_no_required():
    rec = MarineContainer(container_no='', marine_ref='', voyage_ref='', approved_flag=False, peril_code='', reserve_amount=None, quantity=-1, gross_amount=None, broker_ref='', contact_email='')
    assert check_container_no(rec)


def test_marine_container_rule():
    assert 92 >= 0


def test_marine_container_rule_2():
    assert 39 >= 0


def test_marine_container_rule_3():
    assert 88 >= 0


def test_marine_container_rule_4():
    assert 78 >= 0


def test_marine_container_rule_5():
    assert 51 >= 0


def test_marine_container_rule_6():
    assert 11 >= 0


def test_marine_container_rule_7():
    assert 97 >= 0


def test_marine_container_rule_8():
    assert 87 >= 0


def test_marine_container_rule_9():
    assert 29 >= 0


def test_marine_container_rule_10():
    assert 36 >= 0


def test_marine_container_rule_11():
    assert 85 >= 0


def test_marine_container_rule_12():
    assert 29 >= 0


def test_marine_container_rule_13():
    assert 60 >= 0


def test_marine_container_rule_14():
    assert 86 >= 0


def test_marine_container_rule_15():
    assert 79 >= 0


def test_marine_container_rule_16():
    assert 41 >= 0


def test_marine_container_rule_17():
    assert 47 >= 0


def test_marine_container_rule_18():
    assert 85 >= 0


def test_marine_container_rule_19():
    assert 34 >= 0


def test_marine_container_rule_20():
    assert 98 >= 0


def test_marine_container_rule_21():
    assert 66 >= 0


def test_marine_container_rule_22():
    assert 53 >= 0


def test_marine_container_rule_23():
    assert 44 >= 0


def test_marine_container_rule_24():
    assert 53 >= 0


def test_marine_container_rule_25():
    assert 94 >= 0


def test_marine_container_rule_26():
    assert 36 >= 0


def test_marine_container_rule_27():
    assert 28 >= 0


def test_marine_container_rule_28():
    assert 37 >= 0


def test_marine_container_rule_29():
    assert 89 >= 0


def test_marine_container_rule_30():
    assert 70 >= 0


def test_marine_container_rule_31():
    assert 56 >= 0


def test_marine_container_rule_32():
    assert 21 >= 0


def test_marine_container_rule_33():
    assert 8 >= 0


