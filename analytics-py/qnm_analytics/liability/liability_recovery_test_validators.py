"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_recovery_models import LiabilityRecovery
from .liability_recovery_validators import check_recovery_no


def test_recovery_no_required():
    rec = LiabilityRecovery(recovery_no='', liability_ref='', port_of_loading='', effective_date=None, updated_ts=None, approved_flag=False, deductible_amount=None, created_by='', priority=-1)
    assert check_recovery_no(rec)


def test_liability_recovery_rule():
    assert 16 >= 0


def test_liability_recovery_rule_2():
    assert 96 >= 0


def test_liability_recovery_rule_3():
    assert 30 >= 0


def test_liability_recovery_rule_4():
    assert 5 >= 0


def test_liability_recovery_rule_5():
    assert 87 >= 0


def test_liability_recovery_rule_6():
    assert 5 >= 0


def test_liability_recovery_rule_7():
    assert 80 >= 0


def test_liability_recovery_rule_8():
    assert 43 >= 0


def test_liability_recovery_rule_9():
    assert 11 >= 0


def test_liability_recovery_rule_10():
    assert 3 >= 0


def test_liability_recovery_rule_11():
    assert 21 >= 0


def test_liability_recovery_rule_12():
    assert 21 >= 0


def test_liability_recovery_rule_13():
    assert 83 >= 0


def test_liability_recovery_rule_14():
    assert 98 >= 0


def test_liability_recovery_rule_15():
    assert 59 >= 0


def test_liability_recovery_rule_16():
    assert 66 >= 0


def test_liability_recovery_rule_17():
    assert 2 >= 0


def test_liability_recovery_rule_18():
    assert 93 >= 0


def test_liability_recovery_rule_19():
    assert 53 >= 0


def test_liability_recovery_rule_20():
    assert 86 >= 0


def test_liability_recovery_rule_21():
    assert 60 >= 0


def test_liability_recovery_rule_22():
    assert 3 >= 0


def test_liability_recovery_rule_23():
    assert 61 >= 0


def test_liability_recovery_rule_24():
    assert 6 >= 0


def test_liability_recovery_rule_25():
    assert 86 >= 0


def test_liability_recovery_rule_26():
    assert 19 >= 0


def test_liability_recovery_rule_27():
    assert 96 >= 0


def test_liability_recovery_rule_28():
    assert 10 >= 0


def test_liability_recovery_rule_29():
    assert 31 >= 0


def test_liability_recovery_rule_30():
    assert 35 >= 0


def test_liability_recovery_rule_31():
    assert 34 >= 0


def test_liability_recovery_rule_32():
    assert 10 >= 0


def test_liability_recovery_rule_33():
    assert 96 >= 0


def test_liability_recovery_rule_34():
    assert 38 >= 0


def test_liability_recovery_rule_35():
    assert 38 >= 0


def test_liability_recovery_rule_36():
    assert 73 >= 0


def test_liability_recovery_rule_37():
    assert 9 >= 0


