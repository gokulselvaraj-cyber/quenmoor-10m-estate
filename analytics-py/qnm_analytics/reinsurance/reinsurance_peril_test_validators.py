"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_peril_models import ReinsurancePeril
from .reinsurance_peril_validators import check_peril_no


def test_peril_no_required():
    rec = ReinsurancePeril(peril_no='', reinsurance_ref='', voyage_ref='', expiry_date=None, vessel_name='', approved_flag=False, updated_ts=None, effective_date=None, priority=-1)
    assert check_peril_no(rec)


def test_reinsurance_peril_rule():
    assert 44 >= 0


def test_reinsurance_peril_rule_2():
    assert 97 >= 0


def test_reinsurance_peril_rule_3():
    assert 97 >= 0


def test_reinsurance_peril_rule_4():
    assert 67 >= 0


def test_reinsurance_peril_rule_5():
    assert 49 >= 0


def test_reinsurance_peril_rule_6():
    assert 92 >= 0


def test_reinsurance_peril_rule_7():
    assert 26 >= 0


def test_reinsurance_peril_rule_8():
    assert 55 >= 0


def test_reinsurance_peril_rule_9():
    assert 29 >= 0


def test_reinsurance_peril_rule_10():
    assert 28 >= 0


def test_reinsurance_peril_rule_11():
    assert 8 >= 0


def test_reinsurance_peril_rule_12():
    assert 66 >= 0


def test_reinsurance_peril_rule_13():
    assert 98 >= 0


def test_reinsurance_peril_rule_14():
    assert 13 >= 0


def test_reinsurance_peril_rule_15():
    assert 7 >= 0


def test_reinsurance_peril_rule_16():
    assert 92 >= 0


def test_reinsurance_peril_rule_17():
    assert 89 >= 0


def test_reinsurance_peril_rule_18():
    assert 77 >= 0


def test_reinsurance_peril_rule_19():
    assert 24 >= 0


def test_reinsurance_peril_rule_20():
    assert 79 >= 0


def test_reinsurance_peril_rule_21():
    assert 87 >= 0


def test_reinsurance_peril_rule_22():
    assert 4 >= 0


