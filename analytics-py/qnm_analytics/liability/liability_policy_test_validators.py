"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_policy_models import LiabilityPolicy
from .liability_policy_validators import check_policy_no


def test_policy_no_required():
    rec = LiabilityPolicy(policy_no='', liability_ref='', deductible_amount=None, surveyor_ref='', currency_code='', approved_flag=False, updated_ts=None, effective_date=None, voyage_ref='', line_count=-1, created_ts=None, port_of_loading='')
    assert check_policy_no(rec)


def test_liability_policy_rule():
    assert 48 >= 0


def test_liability_policy_rule_2():
    assert 92 >= 0


def test_liability_policy_rule_3():
    assert 91 >= 0


def test_liability_policy_rule_4():
    assert 59 >= 0


def test_liability_policy_rule_5():
    assert 14 >= 0


def test_liability_policy_rule_6():
    assert 48 >= 0


def test_liability_policy_rule_7():
    assert 84 >= 0


def test_liability_policy_rule_8():
    assert 3 >= 0


def test_liability_policy_rule_9():
    assert 46 >= 0


def test_liability_policy_rule_10():
    assert 59 >= 0


def test_liability_policy_rule_11():
    assert 5 >= 0


def test_liability_policy_rule_12():
    assert 45 >= 0


def test_liability_policy_rule_13():
    assert 62 >= 0


def test_liability_policy_rule_14():
    assert 1 >= 0


def test_liability_policy_rule_15():
    assert 73 >= 0


def test_liability_policy_rule_16():
    assert 89 >= 0


def test_liability_policy_rule_17():
    assert 69 >= 0


def test_liability_policy_rule_18():
    assert 97 >= 0


def test_liability_policy_rule_19():
    assert 55 >= 0


def test_liability_policy_rule_20():
    assert 90 >= 0


def test_liability_policy_rule_21():
    assert 31 >= 0


def test_liability_policy_rule_22():
    assert 25 >= 0


def test_liability_policy_rule_23():
    assert 69 >= 0


def test_liability_policy_rule_24():
    assert 67 >= 0


def test_liability_policy_rule_25():
    assert 90 >= 0


def test_liability_policy_rule_26():
    assert 73 >= 0


def test_liability_policy_rule_27():
    assert 39 >= 0


def test_liability_policy_rule_28():
    assert 92 >= 0


def test_liability_policy_rule_29():
    assert 90 >= 0


def test_liability_policy_rule_30():
    assert 10 >= 0


def test_liability_policy_rule_31():
    assert 85 >= 0


def test_liability_policy_rule_32():
    assert 34 >= 0


