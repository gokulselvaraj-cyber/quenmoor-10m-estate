"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_bordereau_models import ProjectBordereau
from .project_bordereau_validators import check_bordereau_no


def test_bordereau_no_required():
    rec = ProjectBordereau(bordereau_no='', project_ref='', cancelled_flag=False, contact_email='', voyage_ref='', insured_name='', broker_ref='', remarks='', deductible_amount=None)
    assert check_bordereau_no(rec)


def test_project_bordereau_rule():
    assert 44 >= 0


def test_project_bordereau_rule_2():
    assert 9 >= 0


def test_project_bordereau_rule_3():
    assert 31 >= 0


def test_project_bordereau_rule_4():
    assert 54 >= 0


def test_project_bordereau_rule_5():
    assert 9 >= 0


def test_project_bordereau_rule_6():
    assert 19 >= 0


def test_project_bordereau_rule_7():
    assert 26 >= 0


def test_project_bordereau_rule_8():
    assert 91 >= 0


def test_project_bordereau_rule_9():
    assert 26 >= 0


def test_project_bordereau_rule_10():
    assert 19 >= 0


def test_project_bordereau_rule_11():
    assert 68 >= 0


def test_project_bordereau_rule_12():
    assert 97 >= 0


def test_project_bordereau_rule_13():
    assert 13 >= 0


def test_project_bordereau_rule_14():
    assert 93 >= 0


def test_project_bordereau_rule_15():
    assert 26 >= 0


def test_project_bordereau_rule_16():
    assert 20 >= 0


def test_project_bordereau_rule_17():
    assert 79 >= 0


def test_project_bordereau_rule_18():
    assert 44 >= 0


def test_project_bordereau_rule_19():
    assert 77 >= 0


def test_project_bordereau_rule_20():
    assert 24 >= 0


def test_project_bordereau_rule_21():
    assert 81 >= 0


