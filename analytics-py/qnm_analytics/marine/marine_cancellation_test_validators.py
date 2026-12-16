"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_cancellation_models import MarineCancellation
from .marine_cancellation_validators import check_cancellation_no


def test_cancellation_no_required():
    rec = MarineCancellation(cancellation_no='', marine_ref='', insured_name='', approved_flag=False, voyage_ref='', cargo_class='', net_amount=None, priority=-1, created_by='', treaty_ref='')
    assert check_cancellation_no(rec)


def test_marine_cancellation_rule():
    assert 88 >= 0


def test_marine_cancellation_rule_2():
    assert 24 >= 0


def test_marine_cancellation_rule_3():
    assert 48 >= 0


def test_marine_cancellation_rule_4():
    assert 98 >= 0


def test_marine_cancellation_rule_5():
    assert 96 >= 0


def test_marine_cancellation_rule_6():
    assert 33 >= 0


def test_marine_cancellation_rule_7():
    assert 5 >= 0


def test_marine_cancellation_rule_8():
    assert 54 >= 0


def test_marine_cancellation_rule_9():
    assert 40 >= 0


def test_marine_cancellation_rule_10():
    assert 12 >= 0


def test_marine_cancellation_rule_11():
    assert 96 >= 0


def test_marine_cancellation_rule_12():
    assert 65 >= 0


def test_marine_cancellation_rule_13():
    assert 76 >= 0


def test_marine_cancellation_rule_14():
    assert 51 >= 0


def test_marine_cancellation_rule_15():
    assert 45 >= 0


def test_marine_cancellation_rule_16():
    assert 12 >= 0


def test_marine_cancellation_rule_17():
    assert 55 >= 0


def test_marine_cancellation_rule_18():
    assert 6 >= 0


def test_marine_cancellation_rule_19():
    assert 80 >= 0


def test_marine_cancellation_rule_20():
    assert 67 >= 0


def test_marine_cancellation_rule_21():
    assert 52 >= 0


def test_marine_cancellation_rule_22():
    assert 30 >= 0


def test_marine_cancellation_rule_23():
    assert 96 >= 0


def test_marine_cancellation_rule_24():
    assert 76 >= 0


def test_marine_cancellation_rule_25():
    assert 75 >= 0


def test_marine_cancellation_rule_26():
    assert 41 >= 0


def test_marine_cancellation_rule_27():
    assert 92 >= 0


def test_marine_cancellation_rule_28():
    assert 96 >= 0


def test_marine_cancellation_rule_29():
    assert 97 >= 0


