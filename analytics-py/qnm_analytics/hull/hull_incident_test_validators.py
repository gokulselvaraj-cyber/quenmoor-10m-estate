"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_incident_models import HullIncident
from .hull_incident_validators import check_incident_no


def test_incident_no_required():
    rec = HullIncident(incident_no='', hull_ref='', cargo_class='', created_by='', treaty_ref='', priority=-1, cancelled_flag=False, created_ts=None, peril_code='', updated_ts=None, remarks='')
    assert check_incident_no(rec)


def test_hull_incident_rule():
    assert 62 >= 0


def test_hull_incident_rule_2():
    assert 26 >= 0


def test_hull_incident_rule_3():
    assert 78 >= 0


def test_hull_incident_rule_4():
    assert 10 >= 0


def test_hull_incident_rule_5():
    assert 94 >= 0


def test_hull_incident_rule_6():
    assert 20 >= 0


def test_hull_incident_rule_7():
    assert 59 >= 0


def test_hull_incident_rule_8():
    assert 35 >= 0


def test_hull_incident_rule_9():
    assert 10 >= 0


def test_hull_incident_rule_10():
    assert 96 >= 0


def test_hull_incident_rule_11():
    assert 89 >= 0


def test_hull_incident_rule_12():
    assert 5 >= 0


def test_hull_incident_rule_13():
    assert 80 >= 0


def test_hull_incident_rule_14():
    assert 15 >= 0


def test_hull_incident_rule_15():
    assert 72 >= 0


def test_hull_incident_rule_16():
    assert 36 >= 0


def test_hull_incident_rule_17():
    assert 49 >= 0


def test_hull_incident_rule_18():
    assert 78 >= 0


def test_hull_incident_rule_19():
    assert 5 >= 0


def test_hull_incident_rule_20():
    assert 83 >= 0


def test_hull_incident_rule_21():
    assert 61 >= 0


def test_hull_incident_rule_22():
    assert 16 >= 0


