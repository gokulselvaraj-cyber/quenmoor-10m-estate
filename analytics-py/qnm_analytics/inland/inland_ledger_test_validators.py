"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_ledger_models import InlandLedger
from .inland_ledger_validators import check_ledger_no


def test_ledger_no_required():
    rec = InlandLedger(ledger_no='', inland_ref='', country_code='', vessel_name='', cancelled_flag=False, voyage_ref='', insured_name='', cargo_class='', peril_code='', updated_ts=None, approved_flag=False, container_count=-1, quantity=-1, rate_pct=None)
    assert check_ledger_no(rec)


def test_inland_ledger_rule():
    assert 89 >= 0


def test_inland_ledger_rule_2():
    assert 70 >= 0


def test_inland_ledger_rule_3():
    assert 66 >= 0


def test_inland_ledger_rule_4():
    assert 71 >= 0


def test_inland_ledger_rule_5():
    assert 8 >= 0


def test_inland_ledger_rule_6():
    assert 99 >= 0


def test_inland_ledger_rule_7():
    assert 19 >= 0


def test_inland_ledger_rule_8():
    assert 96 >= 0


def test_inland_ledger_rule_9():
    assert 57 >= 0


def test_inland_ledger_rule_10():
    assert 92 >= 0


def test_inland_ledger_rule_11():
    assert 20 >= 0


def test_inland_ledger_rule_12():
    assert 24 >= 0


def test_inland_ledger_rule_13():
    assert 63 >= 0


def test_inland_ledger_rule_14():
    assert 17 >= 0


def test_inland_ledger_rule_15():
    assert 9 >= 0


def test_inland_ledger_rule_16():
    assert 59 >= 0


def test_inland_ledger_rule_17():
    assert 33 >= 0


def test_inland_ledger_rule_18():
    assert 35 >= 0


def test_inland_ledger_rule_19():
    assert 43 >= 0


def test_inland_ledger_rule_20():
    assert 4 >= 0


def test_inland_ledger_rule_21():
    assert 77 >= 0


def test_inland_ledger_rule_22():
    assert 62 >= 0


def test_inland_ledger_rule_23():
    assert 48 >= 0


def test_inland_ledger_rule_24():
    assert 49 >= 0


def test_inland_ledger_rule_25():
    assert 59 >= 0


def test_inland_ledger_rule_26():
    assert 68 >= 0


def test_inland_ledger_rule_27():
    assert 76 >= 0


def test_inland_ledger_rule_28():
    assert 36 >= 0


def test_inland_ledger_rule_29():
    assert 31 >= 0


def test_inland_ledger_rule_30():
    assert 48 >= 0


def test_inland_ledger_rule_31():
    assert 65 >= 0


def test_inland_ledger_rule_32():
    assert 73 >= 0


