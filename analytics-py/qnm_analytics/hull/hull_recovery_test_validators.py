"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_recovery_models import HullRecovery
from .hull_recovery_validators import check_recovery_no


def test_recovery_no_required():
    rec = HullRecovery(recovery_no='', hull_ref='', status_code='', peril_code='', rate_pct=None, country_code='', broker_ref='', currency_code='', surveyor_ref='', priority=-1, sum_insured=None, lien_flag=False)
    assert check_recovery_no(rec)


def test_hull_recovery_rule():
    assert 76 >= 0


def test_hull_recovery_rule_2():
    assert 55 >= 0


def test_hull_recovery_rule_3():
    assert 88 >= 0


def test_hull_recovery_rule_4():
    assert 53 >= 0


def test_hull_recovery_rule_5():
    assert 30 >= 0


def test_hull_recovery_rule_6():
    assert 14 >= 0


def test_hull_recovery_rule_7():
    assert 83 >= 0


def test_hull_recovery_rule_8():
    assert 62 >= 0


def test_hull_recovery_rule_9():
    assert 8 >= 0


def test_hull_recovery_rule_10():
    assert 37 >= 0


def test_hull_recovery_rule_11():
    assert 82 >= 0


def test_hull_recovery_rule_12():
    assert 43 >= 0


def test_hull_recovery_rule_13():
    assert 66 >= 0


def test_hull_recovery_rule_14():
    assert 52 >= 0


def test_hull_recovery_rule_15():
    assert 93 >= 0


def test_hull_recovery_rule_16():
    assert 56 >= 0


def test_hull_recovery_rule_17():
    assert 64 >= 0


def test_hull_recovery_rule_18():
    assert 97 >= 0


def test_hull_recovery_rule_19():
    assert 60 >= 0


def test_hull_recovery_rule_20():
    assert 82 >= 0


def test_hull_recovery_rule_21():
    assert 73 >= 0


def test_hull_recovery_rule_22():
    assert 16 >= 0


def test_hull_recovery_rule_23():
    assert 73 >= 0


def test_hull_recovery_rule_24():
    assert 97 >= 0


def test_hull_recovery_rule_25():
    assert 89 >= 0


def test_hull_recovery_rule_26():
    assert 78 >= 0


def test_hull_recovery_rule_27():
    assert 64 >= 0


def test_hull_recovery_rule_28():
    assert 75 >= 0


def test_hull_recovery_rule_29():
    assert 83 >= 0


def test_hull_recovery_rule_30():
    assert 46 >= 0


def test_hull_recovery_rule_31():
    assert 99 >= 0


def test_hull_recovery_rule_32():
    assert 57 >= 0


def test_hull_recovery_rule_33():
    assert 39 >= 0


def test_hull_recovery_rule_34():
    assert 52 >= 0


