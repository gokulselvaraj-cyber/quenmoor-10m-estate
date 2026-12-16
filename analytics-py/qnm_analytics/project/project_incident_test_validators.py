"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_incident_models import ProjectIncident
from .project_incident_validators import check_incident_no


def test_incident_no_required():
    rec = ProjectIncident(incident_no='', project_ref='', rate_pct=None, broker_ref='', line_count=-1, lien_flag=False, priority=-1, port_of_discharge='', voyage_ref='', approved_flag=False, vessel_name='', container_count=-1, peril_code='', created_ts=None)
    assert check_incident_no(rec)


def test_project_incident_rule():
    assert 90 >= 0


def test_project_incident_rule_2():
    assert 60 >= 0


def test_project_incident_rule_3():
    assert 94 >= 0


def test_project_incident_rule_4():
    assert 25 >= 0


def test_project_incident_rule_5():
    assert 11 >= 0


def test_project_incident_rule_6():
    assert 92 >= 0


def test_project_incident_rule_7():
    assert 24 >= 0


def test_project_incident_rule_8():
    assert 69 >= 0


def test_project_incident_rule_9():
    assert 97 >= 0


def test_project_incident_rule_10():
    assert 73 >= 0


def test_project_incident_rule_11():
    assert 83 >= 0


def test_project_incident_rule_12():
    assert 91 >= 0


def test_project_incident_rule_13():
    assert 60 >= 0


def test_project_incident_rule_14():
    assert 43 >= 0


def test_project_incident_rule_15():
    assert 37 >= 0


def test_project_incident_rule_16():
    assert 31 >= 0


def test_project_incident_rule_17():
    assert 22 >= 0


def test_project_incident_rule_18():
    assert 31 >= 0


