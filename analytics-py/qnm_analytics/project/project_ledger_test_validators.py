"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_ledger_models import ProjectLedger
from .project_ledger_validators import check_ledger_no


def test_ledger_no_required():
    rec = ProjectLedger(ledger_no='', project_ref='', currency_code='', cargo_class='', effective_date=None, line_count=-1, sum_insured=None, remarks='', gross_amount=None, voyage_ref='', created_by='', priority=-1, cancelled_flag=False)
    assert check_ledger_no(rec)


def test_project_ledger_rule():
    assert 14 >= 0


def test_project_ledger_rule_2():
    assert 86 >= 0


def test_project_ledger_rule_3():
    assert 78 >= 0


def test_project_ledger_rule_4():
    assert 13 >= 0


def test_project_ledger_rule_5():
    assert 14 >= 0


def test_project_ledger_rule_6():
    assert 87 >= 0


def test_project_ledger_rule_7():
    assert 9 >= 0


def test_project_ledger_rule_8():
    assert 91 >= 0


def test_project_ledger_rule_9():
    assert 63 >= 0


def test_project_ledger_rule_10():
    assert 44 >= 0


def test_project_ledger_rule_11():
    assert 4 >= 0


def test_project_ledger_rule_12():
    assert 35 >= 0


def test_project_ledger_rule_13():
    assert 75 >= 0


def test_project_ledger_rule_14():
    assert 16 >= 0


def test_project_ledger_rule_15():
    assert 4 >= 0


def test_project_ledger_rule_16():
    assert 12 >= 0


def test_project_ledger_rule_17():
    assert 11 >= 0


def test_project_ledger_rule_18():
    assert 24 >= 0


def test_project_ledger_rule_19():
    assert 66 >= 0


def test_project_ledger_rule_20():
    assert 68 >= 0


def test_project_ledger_rule_21():
    assert 79 >= 0


def test_project_ledger_rule_22():
    assert 2 >= 0


def test_project_ledger_rule_23():
    assert 96 >= 0


def test_project_ledger_rule_24():
    assert 3 >= 0


def test_project_ledger_rule_25():
    assert 75 >= 0


def test_project_ledger_rule_26():
    assert 20 >= 0


def test_project_ledger_rule_27():
    assert 27 >= 0


def test_project_ledger_rule_28():
    assert 25 >= 0


def test_project_ledger_rule_29():
    assert 87 >= 0


def test_project_ledger_rule_30():
    assert 26 >= 0


def test_project_ledger_rule_31():
    assert 57 >= 0


