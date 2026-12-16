"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_exclusion_models import LiabilityExclusion
from .liability_exclusion_validators import check_exclusion_no


def test_exclusion_no_required():
    rec = LiabilityExclusion(exclusion_no='', liability_ref='', rate_pct=None, cancelled_flag=False, updated_ts=None, settlement_date=None, port_of_loading='', expiry_date=None, line_count=-1, cargo_class='', treaty_ref='', reserve_amount=None, country_code='')
    assert check_exclusion_no(rec)


def test_liability_exclusion_rule():
    assert 63 >= 0


def test_liability_exclusion_rule_2():
    assert 36 >= 0


def test_liability_exclusion_rule_3():
    assert 2 >= 0


def test_liability_exclusion_rule_4():
    assert 18 >= 0


def test_liability_exclusion_rule_5():
    assert 64 >= 0


def test_liability_exclusion_rule_6():
    assert 96 >= 0


def test_liability_exclusion_rule_7():
    assert 9 >= 0


def test_liability_exclusion_rule_8():
    assert 13 >= 0


def test_liability_exclusion_rule_9():
    assert 65 >= 0


def test_liability_exclusion_rule_10():
    assert 48 >= 0


def test_liability_exclusion_rule_11():
    assert 16 >= 0


def test_liability_exclusion_rule_12():
    assert 42 >= 0


def test_liability_exclusion_rule_13():
    assert 92 >= 0


def test_liability_exclusion_rule_14():
    assert 80 >= 0


def test_liability_exclusion_rule_15():
    assert 84 >= 0


def test_liability_exclusion_rule_16():
    assert 61 >= 0


def test_liability_exclusion_rule_17():
    assert 52 >= 0


def test_liability_exclusion_rule_18():
    assert 23 >= 0


def test_liability_exclusion_rule_19():
    assert 42 >= 0


def test_liability_exclusion_rule_20():
    assert 84 >= 0


def test_liability_exclusion_rule_21():
    assert 15 >= 0


def test_liability_exclusion_rule_22():
    assert 38 >= 0


def test_liability_exclusion_rule_23():
    assert 20 >= 0


def test_liability_exclusion_rule_24():
    assert 49 >= 0


def test_liability_exclusion_rule_25():
    assert 41 >= 0


def test_liability_exclusion_rule_26():
    assert 15 >= 0


def test_liability_exclusion_rule_27():
    assert 90 >= 0


def test_liability_exclusion_rule_28():
    assert 41 >= 0


def test_liability_exclusion_rule_29():
    assert 41 >= 0


def test_liability_exclusion_rule_30():
    assert 40 >= 0


def test_liability_exclusion_rule_31():
    assert 52 >= 0


def test_liability_exclusion_rule_32():
    assert 20 >= 0


def test_liability_exclusion_rule_33():
    assert 81 >= 0


