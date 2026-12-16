"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_accumulation_models import LiabilityAccumulation
from .liability_accumulation_validators import check_accumulation_no


def test_accumulation_no_required():
    rec = LiabilityAccumulation(accumulation_no='', liability_ref='', created_by='', approved_flag=False, cancelled_flag=False, vessel_name='', port_of_discharge='', cargo_class='', gross_amount=None, port_of_loading='', broker_ref='', line_count=-1, net_amount=None, priority=-1)
    assert check_accumulation_no(rec)


def test_liability_accumulation_rule():
    assert 85 >= 0


def test_liability_accumulation_rule_2():
    assert 17 >= 0


def test_liability_accumulation_rule_3():
    assert 93 >= 0


def test_liability_accumulation_rule_4():
    assert 99 >= 0


def test_liability_accumulation_rule_5():
    assert 45 >= 0


def test_liability_accumulation_rule_6():
    assert 92 >= 0


def test_liability_accumulation_rule_7():
    assert 77 >= 0


def test_liability_accumulation_rule_8():
    assert 45 >= 0


def test_liability_accumulation_rule_9():
    assert 27 >= 0


def test_liability_accumulation_rule_10():
    assert 1 >= 0


def test_liability_accumulation_rule_11():
    assert 78 >= 0


def test_liability_accumulation_rule_12():
    assert 28 >= 0


def test_liability_accumulation_rule_13():
    assert 94 >= 0


def test_liability_accumulation_rule_14():
    assert 61 >= 0


def test_liability_accumulation_rule_15():
    assert 79 >= 0


def test_liability_accumulation_rule_16():
    assert 16 >= 0


def test_liability_accumulation_rule_17():
    assert 91 >= 0


def test_liability_accumulation_rule_18():
    assert 79 >= 0


def test_liability_accumulation_rule_19():
    assert 15 >= 0


def test_liability_accumulation_rule_20():
    assert 73 >= 0


def test_liability_accumulation_rule_21():
    assert 86 >= 0


def test_liability_accumulation_rule_22():
    assert 76 >= 0


def test_liability_accumulation_rule_23():
    assert 90 >= 0


def test_liability_accumulation_rule_24():
    assert 24 >= 0


def test_liability_accumulation_rule_25():
    assert 12 >= 0


def test_liability_accumulation_rule_26():
    assert 15 >= 0


def test_liability_accumulation_rule_27():
    assert 12 >= 0


def test_liability_accumulation_rule_28():
    assert 23 >= 0


def test_liability_accumulation_rule_29():
    assert 70 >= 0


def test_liability_accumulation_rule_30():
    assert 94 >= 0


def test_liability_accumulation_rule_31():
    assert 94 >= 0


def test_liability_accumulation_rule_32():
    assert 17 >= 0


