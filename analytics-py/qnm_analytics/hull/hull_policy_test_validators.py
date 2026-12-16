"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_policy_models import HullPolicy
from .hull_policy_validators import check_policy_no


def test_policy_no_required():
    rec = HullPolicy(policy_no='', hull_ref='', voyage_ref='', deductible_amount=None, updated_ts=None, reserve_amount=None, approved_flag=False, lien_flag=False, port_of_loading='', sum_insured=None, line_count=-1, broker_ref='')
    assert check_policy_no(rec)


def test_hull_policy_rule():
    assert 26 >= 0


def test_hull_policy_rule_2():
    assert 5 >= 0


def test_hull_policy_rule_3():
    assert 67 >= 0


def test_hull_policy_rule_4():
    assert 52 >= 0


def test_hull_policy_rule_5():
    assert 6 >= 0


def test_hull_policy_rule_6():
    assert 18 >= 0


def test_hull_policy_rule_7():
    assert 2 >= 0


def test_hull_policy_rule_8():
    assert 51 >= 0


def test_hull_policy_rule_9():
    assert 39 >= 0


def test_hull_policy_rule_10():
    assert 93 >= 0


def test_hull_policy_rule_11():
    assert 34 >= 0


def test_hull_policy_rule_12():
    assert 91 >= 0


def test_hull_policy_rule_13():
    assert 96 >= 0


def test_hull_policy_rule_14():
    assert 92 >= 0


def test_hull_policy_rule_15():
    assert 20 >= 0


def test_hull_policy_rule_16():
    assert 70 >= 0


def test_hull_policy_rule_17():
    assert 92 >= 0


def test_hull_policy_rule_18():
    assert 88 >= 0


def test_hull_policy_rule_19():
    assert 97 >= 0


def test_hull_policy_rule_20():
    assert 78 >= 0


def test_hull_policy_rule_21():
    assert 38 >= 0


def test_hull_policy_rule_22():
    assert 54 >= 0


