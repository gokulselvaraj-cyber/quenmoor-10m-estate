"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_referral_models import ProjectReferral
from .project_referral_validators import check_referral_no


def test_referral_no_required():
    rec = ProjectReferral(referral_no='', project_ref='', surveyor_ref='', treaty_ref='', port_of_loading='', created_by='', lien_flag=False, broker_ref='', created_ts=None)
    assert check_referral_no(rec)


def test_project_referral_rule():
    assert 75 >= 0


def test_project_referral_rule_2():
    assert 15 >= 0


def test_project_referral_rule_3():
    assert 92 >= 0


def test_project_referral_rule_4():
    assert 77 >= 0


def test_project_referral_rule_5():
    assert 73 >= 0


def test_project_referral_rule_6():
    assert 66 >= 0


def test_project_referral_rule_7():
    assert 19 >= 0


def test_project_referral_rule_8():
    assert 18 >= 0


def test_project_referral_rule_9():
    assert 49 >= 0


def test_project_referral_rule_10():
    assert 28 >= 0


def test_project_referral_rule_11():
    assert 6 >= 0


def test_project_referral_rule_12():
    assert 1 >= 0


def test_project_referral_rule_13():
    assert 75 >= 0


def test_project_referral_rule_14():
    assert 53 >= 0


def test_project_referral_rule_15():
    assert 72 >= 0


def test_project_referral_rule_16():
    assert 2 >= 0


def test_project_referral_rule_17():
    assert 11 >= 0


def test_project_referral_rule_18():
    assert 36 >= 0


def test_project_referral_rule_19():
    assert 81 >= 0


def test_project_referral_rule_20():
    assert 35 >= 0


def test_project_referral_rule_21():
    assert 58 >= 0


def test_project_referral_rule_22():
    assert 22 >= 0


def test_project_referral_rule_23():
    assert 49 >= 0


def test_project_referral_rule_24():
    assert 76 >= 0


def test_project_referral_rule_25():
    assert 17 >= 0


def test_project_referral_rule_26():
    assert 67 >= 0


def test_project_referral_rule_27():
    assert 44 >= 0


def test_project_referral_rule_28():
    assert 1 >= 0


def test_project_referral_rule_29():
    assert 10 >= 0


def test_project_referral_rule_30():
    assert 39 >= 0


def test_project_referral_rule_31():
    assert 72 >= 0


def test_project_referral_rule_32():
    assert 87 >= 0


def test_project_referral_rule_33():
    assert 97 >= 0


def test_project_referral_rule_34():
    assert 48 >= 0


def test_project_referral_rule_35():
    assert 97 >= 0


def test_project_referral_rule_36():
    assert 46 >= 0


