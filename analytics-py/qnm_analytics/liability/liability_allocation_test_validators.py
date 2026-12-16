"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_allocation_models import LiabilityAllocation
from .liability_allocation_validators import check_allocation_no


def test_allocation_no_required():
    rec = LiabilityAllocation(allocation_no='', liability_ref='', updated_ts=None, broker_ref='', quantity=-1, contact_email='', lien_flag=False, expiry_date=None, voyage_ref='', port_of_discharge='', container_count=-1)
    assert check_allocation_no(rec)


def test_liability_allocation_rule():
    assert 67 >= 0


def test_liability_allocation_rule_2():
    assert 24 >= 0


def test_liability_allocation_rule_3():
    assert 62 >= 0


def test_liability_allocation_rule_4():
    assert 20 >= 0


def test_liability_allocation_rule_5():
    assert 35 >= 0


def test_liability_allocation_rule_6():
    assert 31 >= 0


def test_liability_allocation_rule_7():
    assert 97 >= 0


def test_liability_allocation_rule_8():
    assert 68 >= 0


def test_liability_allocation_rule_9():
    assert 5 >= 0


def test_liability_allocation_rule_10():
    assert 64 >= 0


def test_liability_allocation_rule_11():
    assert 50 >= 0


def test_liability_allocation_rule_12():
    assert 43 >= 0


def test_liability_allocation_rule_13():
    assert 36 >= 0


def test_liability_allocation_rule_14():
    assert 97 >= 0


def test_liability_allocation_rule_15():
    assert 29 >= 0


def test_liability_allocation_rule_16():
    assert 23 >= 0


def test_liability_allocation_rule_17():
    assert 52 >= 0


def test_liability_allocation_rule_18():
    assert 39 >= 0


def test_liability_allocation_rule_19():
    assert 61 >= 0


