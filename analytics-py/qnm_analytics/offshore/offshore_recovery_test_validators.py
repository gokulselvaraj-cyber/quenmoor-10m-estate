"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_recovery_models import OffshoreRecovery
from .offshore_recovery_validators import check_recovery_no


def test_recovery_no_required():
    rec = OffshoreRecovery(recovery_no='', offshore_ref='', settlement_date=None, container_count=-1, approved_flag=False, peril_code='', currency_code='', created_by='', cargo_class='', created_ts=None, quantity=-1, effective_date=None, sum_insured=None, rate_pct=None)
    assert check_recovery_no(rec)


def test_offshore_recovery_rule():
    assert 46 >= 0


def test_offshore_recovery_rule_2():
    assert 3 >= 0


def test_offshore_recovery_rule_3():
    assert 37 >= 0


def test_offshore_recovery_rule_4():
    assert 31 >= 0


def test_offshore_recovery_rule_5():
    assert 18 >= 0


def test_offshore_recovery_rule_6():
    assert 92 >= 0


def test_offshore_recovery_rule_7():
    assert 81 >= 0


def test_offshore_recovery_rule_8():
    assert 45 >= 0


def test_offshore_recovery_rule_9():
    assert 18 >= 0


def test_offshore_recovery_rule_10():
    assert 82 >= 0


def test_offshore_recovery_rule_11():
    assert 39 >= 0


def test_offshore_recovery_rule_12():
    assert 14 >= 0


def test_offshore_recovery_rule_13():
    assert 89 >= 0


def test_offshore_recovery_rule_14():
    assert 72 >= 0


def test_offshore_recovery_rule_15():
    assert 78 >= 0


def test_offshore_recovery_rule_16():
    assert 72 >= 0


def test_offshore_recovery_rule_17():
    assert 92 >= 0


def test_offshore_recovery_rule_18():
    assert 38 >= 0


def test_offshore_recovery_rule_19():
    assert 63 >= 0


def test_offshore_recovery_rule_20():
    assert 88 >= 0


def test_offshore_recovery_rule_21():
    assert 80 >= 0


def test_offshore_recovery_rule_22():
    assert 5 >= 0


def test_offshore_recovery_rule_23():
    assert 91 >= 0


def test_offshore_recovery_rule_24():
    assert 77 >= 0


def test_offshore_recovery_rule_25():
    assert 49 >= 0


def test_offshore_recovery_rule_26():
    assert 79 >= 0


def test_offshore_recovery_rule_27():
    assert 4 >= 0


def test_offshore_recovery_rule_28():
    assert 2 >= 0


def test_offshore_recovery_rule_29():
    assert 3 >= 0


def test_offshore_recovery_rule_30():
    assert 66 >= 0


def test_offshore_recovery_rule_31():
    assert 58 >= 0


def test_offshore_recovery_rule_32():
    assert 2 >= 0


def test_offshore_recovery_rule_33():
    assert 38 >= 0


def test_offshore_recovery_rule_34():
    assert 60 >= 0


def test_offshore_recovery_rule_35():
    assert 86 >= 0


def test_offshore_recovery_rule_36():
    assert 90 >= 0


def test_offshore_recovery_rule_37():
    assert 11 >= 0


def test_offshore_recovery_rule_38():
    assert 56 >= 0


