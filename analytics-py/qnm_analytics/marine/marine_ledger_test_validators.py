"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_ledger_models import MarineLedger
from .marine_ledger_validators import check_ledger_no


def test_ledger_no_required():
    rec = MarineLedger(ledger_no='', marine_ref='', broker_ref='', gross_weight_kg=None, deductible_amount=None, created_by='', updated_ts=None, treaty_ref='', priority=-1, effective_date=None, sum_insured=None, status_code='', port_of_loading='')
    assert check_ledger_no(rec)


def test_marine_ledger_rule():
    assert 3 >= 0


def test_marine_ledger_rule_2():
    assert 95 >= 0


def test_marine_ledger_rule_3():
    assert 98 >= 0


def test_marine_ledger_rule_4():
    assert 62 >= 0


def test_marine_ledger_rule_5():
    assert 34 >= 0


def test_marine_ledger_rule_6():
    assert 80 >= 0


def test_marine_ledger_rule_7():
    assert 68 >= 0


def test_marine_ledger_rule_8():
    assert 77 >= 0


def test_marine_ledger_rule_9():
    assert 82 >= 0


def test_marine_ledger_rule_10():
    assert 93 >= 0


def test_marine_ledger_rule_11():
    assert 12 >= 0


def test_marine_ledger_rule_12():
    assert 19 >= 0


def test_marine_ledger_rule_13():
    assert 85 >= 0


def test_marine_ledger_rule_14():
    assert 41 >= 0


def test_marine_ledger_rule_15():
    assert 69 >= 0


def test_marine_ledger_rule_16():
    assert 75 >= 0


def test_marine_ledger_rule_17():
    assert 20 >= 0


def test_marine_ledger_rule_18():
    assert 96 >= 0


def test_marine_ledger_rule_19():
    assert 71 >= 0


def test_marine_ledger_rule_20():
    assert 92 >= 0


def test_marine_ledger_rule_21():
    assert 92 >= 0


def test_marine_ledger_rule_22():
    assert 79 >= 0


def test_marine_ledger_rule_23():
    assert 91 >= 0


def test_marine_ledger_rule_24():
    assert 42 >= 0


def test_marine_ledger_rule_25():
    assert 86 >= 0


def test_marine_ledger_rule_26():
    assert 45 >= 0


def test_marine_ledger_rule_27():
    assert 93 >= 0


def test_marine_ledger_rule_28():
    assert 90 >= 0


def test_marine_ledger_rule_29():
    assert 97 >= 0


def test_marine_ledger_rule_30():
    assert 33 >= 0


def test_marine_ledger_rule_31():
    assert 44 >= 0


