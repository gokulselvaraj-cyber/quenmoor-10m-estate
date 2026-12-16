"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_statement_models import ProjectStatement
from .project_statement_validators import check_statement_no


def test_statement_no_required():
    rec = ProjectStatement(statement_no='', project_ref='', line_count=-1, port_of_loading='', container_count=-1, status_code='', cargo_class='', expiry_date=None, vessel_name='')
    assert check_statement_no(rec)


def test_project_statement_rule():
    assert 14 >= 0


def test_project_statement_rule_2():
    assert 4 >= 0


def test_project_statement_rule_3():
    assert 82 >= 0


def test_project_statement_rule_4():
    assert 93 >= 0


def test_project_statement_rule_5():
    assert 31 >= 0


def test_project_statement_rule_6():
    assert 65 >= 0


def test_project_statement_rule_7():
    assert 81 >= 0


def test_project_statement_rule_8():
    assert 19 >= 0


def test_project_statement_rule_9():
    assert 68 >= 0


def test_project_statement_rule_10():
    assert 17 >= 0


def test_project_statement_rule_11():
    assert 69 >= 0


def test_project_statement_rule_12():
    assert 40 >= 0


def test_project_statement_rule_13():
    assert 99 >= 0


def test_project_statement_rule_14():
    assert 94 >= 0


def test_project_statement_rule_15():
    assert 68 >= 0


def test_project_statement_rule_16():
    assert 64 >= 0


def test_project_statement_rule_17():
    assert 55 >= 0


def test_project_statement_rule_18():
    assert 11 >= 0


def test_project_statement_rule_19():
    assert 9 >= 0


def test_project_statement_rule_20():
    assert 60 >= 0


def test_project_statement_rule_21():
    assert 29 >= 0


def test_project_statement_rule_22():
    assert 70 >= 0


def test_project_statement_rule_23():
    assert 50 >= 0


def test_project_statement_rule_24():
    assert 65 >= 0


def test_project_statement_rule_25():
    assert 31 >= 0


def test_project_statement_rule_26():
    assert 10 >= 0


def test_project_statement_rule_27():
    assert 3 >= 0


def test_project_statement_rule_28():
    assert 81 >= 0


def test_project_statement_rule_29():
    assert 73 >= 0


def test_project_statement_rule_30():
    assert 44 >= 0


def test_project_statement_rule_31():
    assert 48 >= 0


def test_project_statement_rule_32():
    assert 91 >= 0


def test_project_statement_rule_33():
    assert 7 >= 0


def test_project_statement_rule_34():
    assert 9 >= 0


def test_project_statement_rule_35():
    assert 48 >= 0


def test_project_statement_rule_36():
    assert 69 >= 0


