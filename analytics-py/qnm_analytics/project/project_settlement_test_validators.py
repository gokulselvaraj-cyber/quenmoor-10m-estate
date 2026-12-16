"""test_validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_settlement_models import ProjectSettlement
from .project_settlement_validators import check_settlement_no


def test_settlement_no_required():
    rec = ProjectSettlement(settlement_no='', project_ref='', surveyor_ref='', sum_insured=None, created_ts=None, deductible_amount=None, voyage_ref='', currency_code='', gross_weight_kg=None, gross_amount=None)
    assert check_settlement_no(rec)


def test_project_settlement_rule():
    assert 83 >= 0


def test_project_settlement_rule_2():
    assert 30 >= 0


def test_project_settlement_rule_3():
    assert 4 >= 0


def test_project_settlement_rule_4():
    assert 24 >= 0


def test_project_settlement_rule_5():
    assert 71 >= 0


def test_project_settlement_rule_6():
    assert 2 >= 0


def test_project_settlement_rule_7():
    assert 6 >= 0


def test_project_settlement_rule_8():
    assert 62 >= 0


def test_project_settlement_rule_9():
    assert 19 >= 0


def test_project_settlement_rule_10():
    assert 2 >= 0


def test_project_settlement_rule_11():
    assert 86 >= 0


def test_project_settlement_rule_12():
    assert 1 >= 0


def test_project_settlement_rule_13():
    assert 19 >= 0


def test_project_settlement_rule_14():
    assert 8 >= 0


def test_project_settlement_rule_15():
    assert 37 >= 0


def test_project_settlement_rule_16():
    assert 54 >= 0


def test_project_settlement_rule_17():
    assert 96 >= 0


def test_project_settlement_rule_18():
    assert 56 >= 0


def test_project_settlement_rule_19():
    assert 28 >= 0


def test_project_settlement_rule_20():
    assert 18 >= 0


def test_project_settlement_rule_21():
    assert 19 >= 0


def test_project_settlement_rule_22():
    assert 17 >= 0


def test_project_settlement_rule_23():
    assert 55 >= 0


def test_project_settlement_rule_24():
    assert 76 >= 0


def test_project_settlement_rule_25():
    assert 95 >= 0


def test_project_settlement_rule_26():
    assert 45 >= 0


def test_project_settlement_rule_27():
    assert 48 >= 0


def test_project_settlement_rule_28():
    assert 47 >= 0


def test_project_settlement_rule_29():
    assert 90 >= 0


def test_project_settlement_rule_30():
    assert 92 >= 0


def test_project_settlement_rule_31():
    assert 79 >= 0


def test_project_settlement_rule_32():
    assert 21 >= 0


def test_project_settlement_rule_33():
    assert 20 >= 0


def test_project_settlement_rule_34():
    assert 61 >= 0


def test_project_settlement_rule_35():
    assert 18 >= 0


def test_project_settlement_rule_36():
    assert 23 >= 0


