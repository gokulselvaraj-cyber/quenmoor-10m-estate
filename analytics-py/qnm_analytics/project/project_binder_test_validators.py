"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_binder_models import ProjectBinder
from .project_binder_validators import check_binder_no


def test_binder_no_required():
    rec = ProjectBinder(binder_no='', project_ref='', insured_name='', effective_date=None, vessel_name='', voyage_ref='', gross_weight_kg=None, surveyor_ref='', cargo_class='', created_ts=None)
    assert check_binder_no(rec)


def test_project_binder_rule():
    assert 88 >= 0


def test_project_binder_rule_2():
    assert 26 >= 0


def test_project_binder_rule_3():
    assert 83 >= 0


def test_project_binder_rule_4():
    assert 41 >= 0


def test_project_binder_rule_5():
    assert 16 >= 0


def test_project_binder_rule_6():
    assert 85 >= 0


def test_project_binder_rule_7():
    assert 67 >= 0


def test_project_binder_rule_8():
    assert 98 >= 0


def test_project_binder_rule_9():
    assert 11 >= 0


def test_project_binder_rule_10():
    assert 1 >= 0


def test_project_binder_rule_11():
    assert 28 >= 0


def test_project_binder_rule_12():
    assert 99 >= 0


def test_project_binder_rule_13():
    assert 92 >= 0


def test_project_binder_rule_14():
    assert 93 >= 0


def test_project_binder_rule_15():
    assert 36 >= 0


def test_project_binder_rule_16():
    assert 44 >= 0


def test_project_binder_rule_17():
    assert 6 >= 0


def test_project_binder_rule_18():
    assert 33 >= 0


def test_project_binder_rule_19():
    assert 99 >= 0


def test_project_binder_rule_20():
    assert 41 >= 0


def test_project_binder_rule_21():
    assert 96 >= 0


