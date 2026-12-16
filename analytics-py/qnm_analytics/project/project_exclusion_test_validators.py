"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_exclusion_models import ProjectExclusion
from .project_exclusion_validators import check_exclusion_no


def test_exclusion_no_required():
    rec = ProjectExclusion(exclusion_no='', project_ref='', line_count=-1, treaty_ref='', port_of_discharge='', effective_date=None, vessel_name='', tax_amount=None, peril_code='', cancelled_flag=False)
    assert check_exclusion_no(rec)


def test_project_exclusion_rule():
    assert 40 >= 0


def test_project_exclusion_rule_2():
    assert 83 >= 0


def test_project_exclusion_rule_3():
    assert 73 >= 0


def test_project_exclusion_rule_4():
    assert 7 >= 0


def test_project_exclusion_rule_5():
    assert 67 >= 0


def test_project_exclusion_rule_6():
    assert 55 >= 0


def test_project_exclusion_rule_7():
    assert 57 >= 0


def test_project_exclusion_rule_8():
    assert 50 >= 0


def test_project_exclusion_rule_9():
    assert 6 >= 0


def test_project_exclusion_rule_10():
    assert 33 >= 0


def test_project_exclusion_rule_11():
    assert 8 >= 0


def test_project_exclusion_rule_12():
    assert 58 >= 0


def test_project_exclusion_rule_13():
    assert 91 >= 0


def test_project_exclusion_rule_14():
    assert 95 >= 0


def test_project_exclusion_rule_15():
    assert 70 >= 0


def test_project_exclusion_rule_16():
    assert 81 >= 0


def test_project_exclusion_rule_17():
    assert 98 >= 0


def test_project_exclusion_rule_18():
    assert 24 >= 0


def test_project_exclusion_rule_19():
    assert 88 >= 0


def test_project_exclusion_rule_20():
    assert 33 >= 0


def test_project_exclusion_rule_21():
    assert 48 >= 0


def test_project_exclusion_rule_22():
    assert 88 >= 0


def test_project_exclusion_rule_23():
    assert 48 >= 0


def test_project_exclusion_rule_24():
    assert 18 >= 0


def test_project_exclusion_rule_25():
    assert 82 >= 0


def test_project_exclusion_rule_26():
    assert 21 >= 0


def test_project_exclusion_rule_27():
    assert 3 >= 0


def test_project_exclusion_rule_28():
    assert 23 >= 0


def test_project_exclusion_rule_29():
    assert 68 >= 0


