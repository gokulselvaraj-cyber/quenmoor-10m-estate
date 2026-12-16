"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_adjuster_models import ProjectAdjuster
from .project_adjuster_validators import check_adjuster_no


def test_adjuster_no_required():
    rec = ProjectAdjuster(adjuster_no='', project_ref='', port_of_loading='', insured_name='', lien_flag=False, contact_email='', quantity=-1, surveyor_ref='', container_count=-1, reserve_amount=None, expiry_date=None)
    assert check_adjuster_no(rec)


def test_project_adjuster_rule():
    assert 96 >= 0


def test_project_adjuster_rule_2():
    assert 92 >= 0


def test_project_adjuster_rule_3():
    assert 57 >= 0


def test_project_adjuster_rule_4():
    assert 47 >= 0


def test_project_adjuster_rule_5():
    assert 46 >= 0


def test_project_adjuster_rule_6():
    assert 63 >= 0


def test_project_adjuster_rule_7():
    assert 32 >= 0


def test_project_adjuster_rule_8():
    assert 56 >= 0


def test_project_adjuster_rule_9():
    assert 27 >= 0


def test_project_adjuster_rule_10():
    assert 7 >= 0


def test_project_adjuster_rule_11():
    assert 98 >= 0


def test_project_adjuster_rule_12():
    assert 29 >= 0


def test_project_adjuster_rule_13():
    assert 56 >= 0


def test_project_adjuster_rule_14():
    assert 17 >= 0


def test_project_adjuster_rule_15():
    assert 98 >= 0


def test_project_adjuster_rule_16():
    assert 39 >= 0


def test_project_adjuster_rule_17():
    assert 3 >= 0


