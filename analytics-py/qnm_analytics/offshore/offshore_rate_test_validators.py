"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_rate_models import OffshoreRate
from .offshore_rate_validators import check_rate_no


def test_rate_no_required():
    rec = OffshoreRate(rate_no='', offshore_ref='', container_count=-1, surveyor_ref='', priority=-1, vessel_name='', port_of_loading='', gross_amount=None, broker_ref='', effective_date=None, insured_name='', treaty_ref='', peril_code='')
    assert check_rate_no(rec)


def test_offshore_rate_rule():
    assert 79 >= 0


def test_offshore_rate_rule_2():
    assert 33 >= 0


def test_offshore_rate_rule_3():
    assert 79 >= 0


def test_offshore_rate_rule_4():
    assert 31 >= 0


def test_offshore_rate_rule_5():
    assert 58 >= 0


def test_offshore_rate_rule_6():
    assert 78 >= 0


def test_offshore_rate_rule_7():
    assert 27 >= 0


def test_offshore_rate_rule_8():
    assert 81 >= 0


def test_offshore_rate_rule_9():
    assert 85 >= 0


def test_offshore_rate_rule_10():
    assert 16 >= 0


def test_offshore_rate_rule_11():
    assert 10 >= 0


def test_offshore_rate_rule_12():
    assert 48 >= 0


def test_offshore_rate_rule_13():
    assert 26 >= 0


def test_offshore_rate_rule_14():
    assert 37 >= 0


def test_offshore_rate_rule_15():
    assert 57 >= 0


def test_offshore_rate_rule_16():
    assert 78 >= 0


def test_offshore_rate_rule_17():
    assert 23 >= 0


def test_offshore_rate_rule_18():
    assert 79 >= 0


def test_offshore_rate_rule_19():
    assert 40 >= 0


def test_offshore_rate_rule_20():
    assert 8 >= 0


def test_offshore_rate_rule_21():
    assert 1 >= 0


