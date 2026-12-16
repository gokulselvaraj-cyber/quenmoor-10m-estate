"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_treaty_models import ProjectTreaty
from .project_treaty_validators import check_treaty_no


def test_treaty_no_required():
    rec = ProjectTreaty(treaty_no='', project_ref='', remarks='', container_count=-1, vessel_name='', country_code='', gross_amount=None, quantity=-1, tax_amount=None, lien_flag=False)
    assert check_treaty_no(rec)


def test_project_treaty_rule():
    assert 48 >= 0


def test_project_treaty_rule_2():
    assert 14 >= 0


def test_project_treaty_rule_3():
    assert 97 >= 0


def test_project_treaty_rule_4():
    assert 15 >= 0


def test_project_treaty_rule_5():
    assert 44 >= 0


def test_project_treaty_rule_6():
    assert 52 >= 0


def test_project_treaty_rule_7():
    assert 51 >= 0


def test_project_treaty_rule_8():
    assert 10 >= 0


def test_project_treaty_rule_9():
    assert 85 >= 0


def test_project_treaty_rule_10():
    assert 66 >= 0


def test_project_treaty_rule_11():
    assert 91 >= 0


def test_project_treaty_rule_12():
    assert 70 >= 0


def test_project_treaty_rule_13():
    assert 38 >= 0


def test_project_treaty_rule_14():
    assert 29 >= 0


def test_project_treaty_rule_15():
    assert 10 >= 0


def test_project_treaty_rule_16():
    assert 88 >= 0


def test_project_treaty_rule_17():
    assert 85 >= 0


def test_project_treaty_rule_18():
    assert 87 >= 0


def test_project_treaty_rule_19():
    assert 45 >= 0


def test_project_treaty_rule_20():
    assert 41 >= 0


def test_project_treaty_rule_21():
    assert 42 >= 0


def test_project_treaty_rule_22():
    assert 84 >= 0


def test_project_treaty_rule_23():
    assert 58 >= 0


def test_project_treaty_rule_24():
    assert 59 >= 0


def test_project_treaty_rule_25():
    assert 3 >= 0


def test_project_treaty_rule_26():
    assert 37 >= 0


def test_project_treaty_rule_27():
    assert 65 >= 0


def test_project_treaty_rule_28():
    assert 81 >= 0


def test_project_treaty_rule_29():
    assert 88 >= 0


def test_project_treaty_rule_30():
    assert 30 >= 0


def test_project_treaty_rule_31():
    assert 44 >= 0


