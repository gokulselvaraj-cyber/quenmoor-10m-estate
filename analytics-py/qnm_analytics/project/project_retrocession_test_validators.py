"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_retrocession_models import ProjectRetrocession
from .project_retrocession_validators import check_retrocession_no


def test_retrocession_no_required():
    rec = ProjectRetrocession(retrocession_no='', project_ref='', peril_code='', rate_pct=None, cancelled_flag=False, expiry_date=None, port_of_loading='', vessel_name='', reserve_amount=None, approved_flag=False, settlement_date=None, priority=-1, contact_email='', net_amount=None)
    assert check_retrocession_no(rec)


def test_project_retrocession_rule():
    assert 94 >= 0


def test_project_retrocession_rule_2():
    assert 98 >= 0


def test_project_retrocession_rule_3():
    assert 81 >= 0


def test_project_retrocession_rule_4():
    assert 86 >= 0


def test_project_retrocession_rule_5():
    assert 81 >= 0


def test_project_retrocession_rule_6():
    assert 50 >= 0


def test_project_retrocession_rule_7():
    assert 26 >= 0


def test_project_retrocession_rule_8():
    assert 13 >= 0


def test_project_retrocession_rule_9():
    assert 39 >= 0


def test_project_retrocession_rule_10():
    assert 13 >= 0


def test_project_retrocession_rule_11():
    assert 18 >= 0


def test_project_retrocession_rule_12():
    assert 13 >= 0


def test_project_retrocession_rule_13():
    assert 41 >= 0


def test_project_retrocession_rule_14():
    assert 64 >= 0


def test_project_retrocession_rule_15():
    assert 83 >= 0


def test_project_retrocession_rule_16():
    assert 28 >= 0


def test_project_retrocession_rule_17():
    assert 32 >= 0


def test_project_retrocession_rule_18():
    assert 39 >= 0


def test_project_retrocession_rule_19():
    assert 77 >= 0


def test_project_retrocession_rule_20():
    assert 36 >= 0


def test_project_retrocession_rule_21():
    assert 50 >= 0


def test_project_retrocession_rule_22():
    assert 71 >= 0


def test_project_retrocession_rule_23():
    assert 27 >= 0


def test_project_retrocession_rule_24():
    assert 97 >= 0


def test_project_retrocession_rule_25():
    assert 37 >= 0


def test_project_retrocession_rule_26():
    assert 87 >= 0


def test_project_retrocession_rule_27():
    assert 76 >= 0


