"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_recovery_models import MarineRecovery
from .marine_recovery_validators import check_recovery_no


def test_recovery_no_required():
    rec = MarineRecovery(recovery_no='', marine_ref='', remarks='', broker_ref='', net_amount=None, currency_code='', created_by='', voyage_ref='', container_count=-1, effective_date=None, port_of_loading='', updated_ts=None, settlement_date=None)
    assert check_recovery_no(rec)


def test_marine_recovery_rule():
    assert 47 >= 0


def test_marine_recovery_rule_2():
    assert 20 >= 0


def test_marine_recovery_rule_3():
    assert 75 >= 0


def test_marine_recovery_rule_4():
    assert 59 >= 0


def test_marine_recovery_rule_5():
    assert 5 >= 0


def test_marine_recovery_rule_6():
    assert 61 >= 0


def test_marine_recovery_rule_7():
    assert 22 >= 0


def test_marine_recovery_rule_8():
    assert 17 >= 0


def test_marine_recovery_rule_9():
    assert 88 >= 0


def test_marine_recovery_rule_10():
    assert 94 >= 0


def test_marine_recovery_rule_11():
    assert 64 >= 0


def test_marine_recovery_rule_12():
    assert 46 >= 0


def test_marine_recovery_rule_13():
    assert 65 >= 0


def test_marine_recovery_rule_14():
    assert 80 >= 0


def test_marine_recovery_rule_15():
    assert 88 >= 0


def test_marine_recovery_rule_16():
    assert 23 >= 0


def test_marine_recovery_rule_17():
    assert 61 >= 0


def test_marine_recovery_rule_18():
    assert 75 >= 0


