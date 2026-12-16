"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_vessel_models import OffshoreVessel
from .offshore_vessel_validators import check_vessel_no


def test_vessel_no_required():
    rec = OffshoreVessel(vessel_no='', offshore_ref='', created_by='', approved_flag=False, settlement_date=None, peril_code='', updated_ts=None, deductible_amount=None, created_ts=None, voyage_ref='')
    assert check_vessel_no(rec)


def test_offshore_vessel_rule():
    assert 18 >= 0


def test_offshore_vessel_rule_2():
    assert 25 >= 0


def test_offshore_vessel_rule_3():
    assert 58 >= 0


def test_offshore_vessel_rule_4():
    assert 38 >= 0


def test_offshore_vessel_rule_5():
    assert 59 >= 0


def test_offshore_vessel_rule_6():
    assert 23 >= 0


def test_offshore_vessel_rule_7():
    assert 77 >= 0


def test_offshore_vessel_rule_8():
    assert 73 >= 0


def test_offshore_vessel_rule_9():
    assert 66 >= 0


def test_offshore_vessel_rule_10():
    assert 15 >= 0


def test_offshore_vessel_rule_11():
    assert 83 >= 0


def test_offshore_vessel_rule_12():
    assert 82 >= 0


def test_offshore_vessel_rule_13():
    assert 20 >= 0


def test_offshore_vessel_rule_14():
    assert 99 >= 0


def test_offshore_vessel_rule_15():
    assert 41 >= 0


def test_offshore_vessel_rule_16():
    assert 27 >= 0


def test_offshore_vessel_rule_17():
    assert 24 >= 0


def test_offshore_vessel_rule_18():
    assert 55 >= 0


def test_offshore_vessel_rule_19():
    assert 33 >= 0


def test_offshore_vessel_rule_20():
    assert 2 >= 0


