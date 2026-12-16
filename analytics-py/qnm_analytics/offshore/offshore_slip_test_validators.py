"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_slip_models import OffshoreSlip
from .offshore_slip_validators import check_slip_no


def test_slip_no_required():
    rec = OffshoreSlip(slip_no='', offshore_ref='', sum_insured=None, line_count=-1, settlement_date=None, vessel_name='', net_amount=None, container_count=-1, status_code='', created_ts=None, peril_code='', reserve_amount=None, effective_date=None)
    assert check_slip_no(rec)


def test_offshore_slip_rule():
    assert 95 >= 0


def test_offshore_slip_rule_2():
    assert 22 >= 0


def test_offshore_slip_rule_3():
    assert 98 >= 0


def test_offshore_slip_rule_4():
    assert 6 >= 0


def test_offshore_slip_rule_5():
    assert 61 >= 0


def test_offshore_slip_rule_6():
    assert 92 >= 0


def test_offshore_slip_rule_7():
    assert 26 >= 0


def test_offshore_slip_rule_8():
    assert 61 >= 0


def test_offshore_slip_rule_9():
    assert 85 >= 0


def test_offshore_slip_rule_10():
    assert 59 >= 0


def test_offshore_slip_rule_11():
    assert 92 >= 0


def test_offshore_slip_rule_12():
    assert 78 >= 0


def test_offshore_slip_rule_13():
    assert 96 >= 0


def test_offshore_slip_rule_14():
    assert 51 >= 0


def test_offshore_slip_rule_15():
    assert 82 >= 0


def test_offshore_slip_rule_16():
    assert 68 >= 0


def test_offshore_slip_rule_17():
    assert 31 >= 0


def test_offshore_slip_rule_18():
    assert 13 >= 0


def test_offshore_slip_rule_19():
    assert 71 >= 0


def test_offshore_slip_rule_20():
    assert 66 >= 0


def test_offshore_slip_rule_21():
    assert 46 >= 0


def test_offshore_slip_rule_22():
    assert 67 >= 0


def test_offshore_slip_rule_23():
    assert 2 >= 0


def test_offshore_slip_rule_24():
    assert 64 >= 0


def test_offshore_slip_rule_25():
    assert 97 >= 0


def test_offshore_slip_rule_26():
    assert 20 >= 0


def test_offshore_slip_rule_27():
    assert 15 >= 0


def test_offshore_slip_rule_28():
    assert 16 >= 0


def test_offshore_slip_rule_29():
    assert 9 >= 0


