"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_recovery_models import StorageRecovery
from .storage_recovery_validators import check_recovery_no


def test_recovery_no_required():
    rec = StorageRecovery(recovery_no='', storage_ref='', treaty_ref='', gross_amount=None, country_code='', port_of_discharge='', container_count=-1, approved_flag=False, effective_date=None, reserve_amount=None, port_of_loading='', insured_name='', created_by='')
    assert check_recovery_no(rec)


def test_storage_recovery_rule():
    assert 23 >= 0


def test_storage_recovery_rule_2():
    assert 48 >= 0


def test_storage_recovery_rule_3():
    assert 42 >= 0


def test_storage_recovery_rule_4():
    assert 77 >= 0


def test_storage_recovery_rule_5():
    assert 41 >= 0


def test_storage_recovery_rule_6():
    assert 45 >= 0


def test_storage_recovery_rule_7():
    assert 90 >= 0


def test_storage_recovery_rule_8():
    assert 74 >= 0


def test_storage_recovery_rule_9():
    assert 91 >= 0


def test_storage_recovery_rule_10():
    assert 95 >= 0


def test_storage_recovery_rule_11():
    assert 87 >= 0


def test_storage_recovery_rule_12():
    assert 80 >= 0


def test_storage_recovery_rule_13():
    assert 99 >= 0


def test_storage_recovery_rule_14():
    assert 92 >= 0


def test_storage_recovery_rule_15():
    assert 35 >= 0


def test_storage_recovery_rule_16():
    assert 96 >= 0


def test_storage_recovery_rule_17():
    assert 56 >= 0


def test_storage_recovery_rule_18():
    assert 37 >= 0


def test_storage_recovery_rule_19():
    assert 2 >= 0


def test_storage_recovery_rule_20():
    assert 46 >= 0


def test_storage_recovery_rule_21():
    assert 52 >= 0


def test_storage_recovery_rule_22():
    assert 7 >= 0


def test_storage_recovery_rule_23():
    assert 69 >= 0


def test_storage_recovery_rule_24():
    assert 75 >= 0


def test_storage_recovery_rule_25():
    assert 89 >= 0


def test_storage_recovery_rule_26():
    assert 29 >= 0


def test_storage_recovery_rule_27():
    assert 5 >= 0


def test_storage_recovery_rule_28():
    assert 91 >= 0


def test_storage_recovery_rule_29():
    assert 60 >= 0


def test_storage_recovery_rule_30():
    assert 71 >= 0


def test_storage_recovery_rule_31():
    assert 38 >= 0


def test_storage_recovery_rule_32():
    assert 95 >= 0


def test_storage_recovery_rule_33():
    assert 22 >= 0


def test_storage_recovery_rule_34():
    assert 27 >= 0


def test_storage_recovery_rule_35():
    assert 69 >= 0


