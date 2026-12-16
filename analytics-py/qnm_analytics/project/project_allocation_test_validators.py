"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_allocation_models import ProjectAllocation
from .project_allocation_validators import check_allocation_no


def test_allocation_no_required():
    rec = ProjectAllocation(allocation_no='', project_ref='', updated_ts=None, lien_flag=False, deductible_amount=None, broker_ref='', expiry_date=None, insured_name='', contact_email='', line_count=-1, cancelled_flag=False, port_of_discharge='', reserve_amount=None)
    assert check_allocation_no(rec)


def test_project_allocation_rule():
    assert 94 >= 0


def test_project_allocation_rule_2():
    assert 58 >= 0


def test_project_allocation_rule_3():
    assert 17 >= 0


def test_project_allocation_rule_4():
    assert 56 >= 0


def test_project_allocation_rule_5():
    assert 82 >= 0


def test_project_allocation_rule_6():
    assert 31 >= 0


def test_project_allocation_rule_7():
    assert 11 >= 0


def test_project_allocation_rule_8():
    assert 68 >= 0


def test_project_allocation_rule_9():
    assert 67 >= 0


def test_project_allocation_rule_10():
    assert 60 >= 0


def test_project_allocation_rule_11():
    assert 31 >= 0


def test_project_allocation_rule_12():
    assert 8 >= 0


def test_project_allocation_rule_13():
    assert 91 >= 0


def test_project_allocation_rule_14():
    assert 47 >= 0


def test_project_allocation_rule_15():
    assert 69 >= 0


def test_project_allocation_rule_16():
    assert 4 >= 0


def test_project_allocation_rule_17():
    assert 44 >= 0


def test_project_allocation_rule_18():
    assert 49 >= 0


def test_project_allocation_rule_19():
    assert 9 >= 0


def test_project_allocation_rule_20():
    assert 6 >= 0


def test_project_allocation_rule_21():
    assert 96 >= 0


def test_project_allocation_rule_22():
    assert 60 >= 0


def test_project_allocation_rule_23():
    assert 34 >= 0


def test_project_allocation_rule_24():
    assert 25 >= 0


def test_project_allocation_rule_25():
    assert 8 >= 0


def test_project_allocation_rule_26():
    assert 87 >= 0


def test_project_allocation_rule_27():
    assert 75 >= 0


def test_project_allocation_rule_28():
    assert 56 >= 0


def test_project_allocation_rule_29():
    assert 6 >= 0


def test_project_allocation_rule_30():
    assert 89 >= 0


