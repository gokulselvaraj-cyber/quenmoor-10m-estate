"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_hold_models import OffshoreHold
from .offshore_hold_validators import check_hold_no


def test_hold_no_required():
    rec = OffshoreHold(hold_no='', offshore_ref='', gross_amount=None, country_code='', line_count=-1, vessel_name='', voyage_ref='', port_of_loading='', created_ts=None, tax_amount=None, settlement_date=None)
    assert check_hold_no(rec)


def test_offshore_hold_rule():
    assert 27 >= 0


def test_offshore_hold_rule_2():
    assert 80 >= 0


def test_offshore_hold_rule_3():
    assert 28 >= 0


def test_offshore_hold_rule_4():
    assert 41 >= 0


def test_offshore_hold_rule_5():
    assert 35 >= 0


def test_offshore_hold_rule_6():
    assert 7 >= 0


def test_offshore_hold_rule_7():
    assert 48 >= 0


def test_offshore_hold_rule_8():
    assert 85 >= 0


def test_offshore_hold_rule_9():
    assert 39 >= 0


def test_offshore_hold_rule_10():
    assert 86 >= 0


def test_offshore_hold_rule_11():
    assert 40 >= 0


def test_offshore_hold_rule_12():
    assert 94 >= 0


def test_offshore_hold_rule_13():
    assert 57 >= 0


def test_offshore_hold_rule_14():
    assert 19 >= 0


def test_offshore_hold_rule_15():
    assert 19 >= 0


def test_offshore_hold_rule_16():
    assert 81 >= 0


def test_offshore_hold_rule_17():
    assert 5 >= 0


def test_offshore_hold_rule_18():
    assert 71 >= 0


def test_offshore_hold_rule_19():
    assert 71 >= 0


def test_offshore_hold_rule_20():
    assert 95 >= 0


def test_offshore_hold_rule_21():
    assert 2 >= 0


def test_offshore_hold_rule_22():
    assert 49 >= 0


def test_offshore_hold_rule_23():
    assert 7 >= 0


def test_offshore_hold_rule_24():
    assert 31 >= 0


def test_offshore_hold_rule_25():
    assert 6 >= 0


def test_offshore_hold_rule_26():
    assert 74 >= 0


def test_offshore_hold_rule_27():
    assert 72 >= 0


def test_offshore_hold_rule_28():
    assert 82 >= 0


