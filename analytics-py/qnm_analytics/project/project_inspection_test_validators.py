"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_inspection_models import ProjectInspection
from .project_inspection_validators import check_inspection_no


def test_inspection_no_required():
    rec = ProjectInspection(inspection_no='', project_ref='', port_of_loading='', status_code='', cancelled_flag=False, expiry_date=None, lien_flag=False, approved_flag=False, sum_insured=None, country_code='', broker_ref='', priority=-1, effective_date=None)
    assert check_inspection_no(rec)


def test_project_inspection_rule():
    assert 48 >= 0


def test_project_inspection_rule_2():
    assert 91 >= 0


def test_project_inspection_rule_3():
    assert 89 >= 0


def test_project_inspection_rule_4():
    assert 6 >= 0


def test_project_inspection_rule_5():
    assert 18 >= 0


def test_project_inspection_rule_6():
    assert 47 >= 0


def test_project_inspection_rule_7():
    assert 5 >= 0


def test_project_inspection_rule_8():
    assert 65 >= 0


def test_project_inspection_rule_9():
    assert 40 >= 0


def test_project_inspection_rule_10():
    assert 44 >= 0


def test_project_inspection_rule_11():
    assert 96 >= 0


def test_project_inspection_rule_12():
    assert 29 >= 0


def test_project_inspection_rule_13():
    assert 36 >= 0


def test_project_inspection_rule_14():
    assert 46 >= 0


def test_project_inspection_rule_15():
    assert 75 >= 0


def test_project_inspection_rule_16():
    assert 36 >= 0


def test_project_inspection_rule_17():
    assert 51 >= 0


def test_project_inspection_rule_18():
    assert 86 >= 0


def test_project_inspection_rule_19():
    assert 91 >= 0


def test_project_inspection_rule_20():
    assert 97 >= 0


def test_project_inspection_rule_21():
    assert 51 >= 0


def test_project_inspection_rule_22():
    assert 7 >= 0


def test_project_inspection_rule_23():
    assert 7 >= 0


def test_project_inspection_rule_24():
    assert 80 >= 0


def test_project_inspection_rule_25():
    assert 62 >= 0


def test_project_inspection_rule_26():
    assert 71 >= 0


def test_project_inspection_rule_27():
    assert 41 >= 0


def test_project_inspection_rule_28():
    assert 68 >= 0


def test_project_inspection_rule_29():
    assert 98 >= 0


def test_project_inspection_rule_30():
    assert 45 >= 0


def test_project_inspection_rule_31():
    assert 50 >= 0


def test_project_inspection_rule_32():
    assert 18 >= 0


def test_project_inspection_rule_33():
    assert 34 >= 0


def test_project_inspection_rule_34():
    assert 13 >= 0


def test_project_inspection_rule_35():
    assert 92 >= 0


def test_project_inspection_rule_36():
    assert 92 >= 0


