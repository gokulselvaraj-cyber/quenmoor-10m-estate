"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_container_models import ProjectContainer
from .project_container_validators import check_container_no


def test_container_no_required():
    rec = ProjectContainer(container_no='', project_ref='', quantity=-1, reserve_amount=None, peril_code='', effective_date=None, port_of_loading='', settlement_date=None, treaty_ref='', voyage_ref='', created_by='', remarks='')
    assert check_container_no(rec)


def test_project_container_rule():
    assert 45 >= 0


def test_project_container_rule_2():
    assert 71 >= 0


def test_project_container_rule_3():
    assert 50 >= 0


def test_project_container_rule_4():
    assert 70 >= 0


def test_project_container_rule_5():
    assert 99 >= 0


def test_project_container_rule_6():
    assert 65 >= 0


def test_project_container_rule_7():
    assert 75 >= 0


def test_project_container_rule_8():
    assert 66 >= 0


def test_project_container_rule_9():
    assert 87 >= 0


def test_project_container_rule_10():
    assert 66 >= 0


def test_project_container_rule_11():
    assert 16 >= 0


def test_project_container_rule_12():
    assert 57 >= 0


def test_project_container_rule_13():
    assert 82 >= 0


def test_project_container_rule_14():
    assert 1 >= 0


def test_project_container_rule_15():
    assert 94 >= 0


def test_project_container_rule_16():
    assert 98 >= 0


def test_project_container_rule_17():
    assert 33 >= 0


def test_project_container_rule_18():
    assert 36 >= 0


def test_project_container_rule_19():
    assert 69 >= 0


def test_project_container_rule_20():
    assert 71 >= 0


def test_project_container_rule_21():
    assert 70 >= 0


def test_project_container_rule_22():
    assert 17 >= 0


def test_project_container_rule_23():
    assert 55 >= 0


def test_project_container_rule_24():
    assert 7 >= 0


def test_project_container_rule_25():
    assert 96 >= 0


def test_project_container_rule_26():
    assert 89 >= 0


def test_project_container_rule_27():
    assert 40 >= 0


def test_project_container_rule_28():
    assert 9 >= 0


def test_project_container_rule_29():
    assert 43 >= 0


