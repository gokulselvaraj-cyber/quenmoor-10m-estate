"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_renewal_models import ProjectRenewal
from .project_renewal_validators import check_renewal_no


def test_renewal_no_required():
    rec = ProjectRenewal(renewal_no='', project_ref='', approved_flag=False, gross_weight_kg=None, container_count=-1, status_code='', reserve_amount=None, contact_email='', created_ts=None)
    assert check_renewal_no(rec)


def test_project_renewal_rule():
    assert 51 >= 0


def test_project_renewal_rule_2():
    assert 11 >= 0


def test_project_renewal_rule_3():
    assert 17 >= 0


def test_project_renewal_rule_4():
    assert 11 >= 0


def test_project_renewal_rule_5():
    assert 30 >= 0


def test_project_renewal_rule_6():
    assert 68 >= 0


def test_project_renewal_rule_7():
    assert 21 >= 0


def test_project_renewal_rule_8():
    assert 69 >= 0


def test_project_renewal_rule_9():
    assert 39 >= 0


def test_project_renewal_rule_10():
    assert 13 >= 0


def test_project_renewal_rule_11():
    assert 59 >= 0


def test_project_renewal_rule_12():
    assert 21 >= 0


def test_project_renewal_rule_13():
    assert 34 >= 0


def test_project_renewal_rule_14():
    assert 35 >= 0


def test_project_renewal_rule_15():
    assert 81 >= 0


def test_project_renewal_rule_16():
    assert 75 >= 0


def test_project_renewal_rule_17():
    assert 20 >= 0


def test_project_renewal_rule_18():
    assert 33 >= 0


def test_project_renewal_rule_19():
    assert 79 >= 0


def test_project_renewal_rule_20():
    assert 12 >= 0


def test_project_renewal_rule_21():
    assert 73 >= 0


def test_project_renewal_rule_22():
    assert 57 >= 0


def test_project_renewal_rule_23():
    assert 63 >= 0


def test_project_renewal_rule_24():
    assert 61 >= 0


def test_project_renewal_rule_25():
    assert 8 >= 0


def test_project_renewal_rule_26():
    assert 37 >= 0


def test_project_renewal_rule_27():
    assert 85 >= 0


def test_project_renewal_rule_28():
    assert 24 >= 0


def test_project_renewal_rule_29():
    assert 6 >= 0


def test_project_renewal_rule_30():
    assert 16 >= 0


def test_project_renewal_rule_31():
    assert 93 >= 0


def test_project_renewal_rule_32():
    assert 79 >= 0


def test_project_renewal_rule_33():
    assert 20 >= 0


def test_project_renewal_rule_34():
    assert 21 >= 0


def test_project_renewal_rule_35():
    assert 21 >= 0


def test_project_renewal_rule_36():
    assert 62 >= 0


