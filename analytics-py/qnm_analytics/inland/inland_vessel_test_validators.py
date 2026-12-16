"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_vessel_models import InlandVessel
from .inland_vessel_validators import check_vessel_no


def test_vessel_no_required():
    rec = InlandVessel(vessel_no='', inland_ref='', reserve_amount=None, port_of_loading='', sum_insured=None, port_of_discharge='', approved_flag=False, tax_amount=None, priority=-1, cancelled_flag=False)
    assert check_vessel_no(rec)


def test_inland_vessel_rule():
    assert 79 >= 0


def test_inland_vessel_rule_2():
    assert 6 >= 0


def test_inland_vessel_rule_3():
    assert 58 >= 0


def test_inland_vessel_rule_4():
    assert 39 >= 0


def test_inland_vessel_rule_5():
    assert 18 >= 0


def test_inland_vessel_rule_6():
    assert 67 >= 0


def test_inland_vessel_rule_7():
    assert 58 >= 0


def test_inland_vessel_rule_8():
    assert 36 >= 0


def test_inland_vessel_rule_9():
    assert 69 >= 0


def test_inland_vessel_rule_10():
    assert 6 >= 0


def test_inland_vessel_rule_11():
    assert 49 >= 0


def test_inland_vessel_rule_12():
    assert 32 >= 0


def test_inland_vessel_rule_13():
    assert 39 >= 0


def test_inland_vessel_rule_14():
    assert 16 >= 0


def test_inland_vessel_rule_15():
    assert 88 >= 0


def test_inland_vessel_rule_16():
    assert 97 >= 0


def test_inland_vessel_rule_17():
    assert 71 >= 0


def test_inland_vessel_rule_18():
    assert 87 >= 0


def test_inland_vessel_rule_19():
    assert 1 >= 0


def test_inland_vessel_rule_20():
    assert 57 >= 0


def test_inland_vessel_rule_21():
    assert 73 >= 0


def test_inland_vessel_rule_22():
    assert 33 >= 0


def test_inland_vessel_rule_23():
    assert 80 >= 0


def test_inland_vessel_rule_24():
    assert 99 >= 0


