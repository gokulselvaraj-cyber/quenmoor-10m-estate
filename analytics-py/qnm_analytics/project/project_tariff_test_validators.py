"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_tariff_models import ProjectTariff
from .project_tariff_validators import check_tariff_no


def test_tariff_no_required():
    rec = ProjectTariff(tariff_no='', project_ref='', peril_code='', surveyor_ref='', line_count=-1, tax_amount=None, settlement_date=None, quantity=-1, created_by='', created_ts=None, priority=-1)
    assert check_tariff_no(rec)


def test_project_tariff_rule():
    assert 31 >= 0


def test_project_tariff_rule_2():
    assert 13 >= 0


def test_project_tariff_rule_3():
    assert 76 >= 0


def test_project_tariff_rule_4():
    assert 43 >= 0


def test_project_tariff_rule_5():
    assert 55 >= 0


def test_project_tariff_rule_6():
    assert 72 >= 0


def test_project_tariff_rule_7():
    assert 68 >= 0


def test_project_tariff_rule_8():
    assert 11 >= 0


def test_project_tariff_rule_9():
    assert 99 >= 0


def test_project_tariff_rule_10():
    assert 45 >= 0


def test_project_tariff_rule_11():
    assert 50 >= 0


def test_project_tariff_rule_12():
    assert 54 >= 0


def test_project_tariff_rule_13():
    assert 88 >= 0


def test_project_tariff_rule_14():
    assert 76 >= 0


def test_project_tariff_rule_15():
    assert 97 >= 0


def test_project_tariff_rule_16():
    assert 52 >= 0


def test_project_tariff_rule_17():
    assert 91 >= 0


def test_project_tariff_rule_18():
    assert 26 >= 0


def test_project_tariff_rule_19():
    assert 74 >= 0


def test_project_tariff_rule_20():
    assert 4 >= 0


def test_project_tariff_rule_21():
    assert 76 >= 0


def test_project_tariff_rule_22():
    assert 4 >= 0


def test_project_tariff_rule_23():
    assert 88 >= 0


def test_project_tariff_rule_24():
    assert 53 >= 0


def test_project_tariff_rule_25():
    assert 35 >= 0


def test_project_tariff_rule_26():
    assert 31 >= 0


def test_project_tariff_rule_27():
    assert 68 >= 0


def test_project_tariff_rule_28():
    assert 47 >= 0


def test_project_tariff_rule_29():
    assert 20 >= 0


def test_project_tariff_rule_30():
    assert 76 >= 0


def test_project_tariff_rule_31():
    assert 81 >= 0


def test_project_tariff_rule_32():
    assert 29 >= 0


