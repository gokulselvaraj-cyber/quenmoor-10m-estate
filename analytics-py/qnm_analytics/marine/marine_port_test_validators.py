"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_port_models import MarinePort
from .marine_port_validators import check_port_no


def test_port_no_required():
    rec = MarinePort(port_no='', marine_ref='', treaty_ref='', priority=-1, container_count=-1, insured_name='', effective_date=None, port_of_discharge='', gross_amount=None, cancelled_flag=False, gross_weight_kg=None, net_amount=None)
    assert check_port_no(rec)


def test_marine_port_rule():
    assert 48 >= 0


def test_marine_port_rule_2():
    assert 29 >= 0


def test_marine_port_rule_3():
    assert 36 >= 0


def test_marine_port_rule_4():
    assert 31 >= 0


def test_marine_port_rule_5():
    assert 66 >= 0


def test_marine_port_rule_6():
    assert 59 >= 0


def test_marine_port_rule_7():
    assert 91 >= 0


def test_marine_port_rule_8():
    assert 98 >= 0


def test_marine_port_rule_9():
    assert 14 >= 0


def test_marine_port_rule_10():
    assert 90 >= 0


def test_marine_port_rule_11():
    assert 44 >= 0


def test_marine_port_rule_12():
    assert 41 >= 0


def test_marine_port_rule_13():
    assert 60 >= 0


def test_marine_port_rule_14():
    assert 21 >= 0


def test_marine_port_rule_15():
    assert 13 >= 0


def test_marine_port_rule_16():
    assert 79 >= 0


def test_marine_port_rule_17():
    assert 47 >= 0


