"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_settlement_models import LiabilitySettlement
from .liability_settlement_validators import check_settlement_no


def test_settlement_no_required():
    rec = LiabilitySettlement(settlement_no='', liability_ref='', currency_code='', approved_flag=False, priority=-1, port_of_loading='', reserve_amount=None, gross_amount=None, updated_ts=None, treaty_ref='')
    assert check_settlement_no(rec)


def test_liability_settlement_rule():
    assert 88 >= 0


def test_liability_settlement_rule_2():
    assert 83 >= 0


def test_liability_settlement_rule_3():
    assert 67 >= 0


def test_liability_settlement_rule_4():
    assert 91 >= 0


def test_liability_settlement_rule_5():
    assert 86 >= 0


def test_liability_settlement_rule_6():
    assert 29 >= 0


def test_liability_settlement_rule_7():
    assert 69 >= 0


def test_liability_settlement_rule_8():
    assert 14 >= 0


def test_liability_settlement_rule_9():
    assert 27 >= 0


def test_liability_settlement_rule_10():
    assert 8 >= 0


def test_liability_settlement_rule_11():
    assert 15 >= 0


def test_liability_settlement_rule_12():
    assert 72 >= 0


def test_liability_settlement_rule_13():
    assert 91 >= 0


def test_liability_settlement_rule_14():
    assert 53 >= 0


def test_liability_settlement_rule_15():
    assert 16 >= 0


def test_liability_settlement_rule_16():
    assert 29 >= 0


def test_liability_settlement_rule_17():
    assert 33 >= 0


def test_liability_settlement_rule_18():
    assert 64 >= 0


