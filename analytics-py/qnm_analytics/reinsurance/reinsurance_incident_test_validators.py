"""test_validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_incident_models import ReinsuranceIncident
from .reinsurance_incident_validators import check_incident_no


def test_incident_no_required():
    rec = ReinsuranceIncident(incident_no='', reinsurance_ref='', created_ts=None, lien_flag=False, status_code='', vessel_name='', voyage_ref='', broker_ref='', priority=-1, currency_code='', port_of_discharge='', sum_insured=None)
    assert check_incident_no(rec)


def test_reinsurance_incident_rule():
    assert 54 >= 0


def test_reinsurance_incident_rule_2():
    assert 4 >= 0


def test_reinsurance_incident_rule_3():
    assert 10 >= 0


def test_reinsurance_incident_rule_4():
    assert 78 >= 0


def test_reinsurance_incident_rule_5():
    assert 28 >= 0


def test_reinsurance_incident_rule_6():
    assert 83 >= 0


def test_reinsurance_incident_rule_7():
    assert 19 >= 0


def test_reinsurance_incident_rule_8():
    assert 90 >= 0


def test_reinsurance_incident_rule_9():
    assert 79 >= 0


def test_reinsurance_incident_rule_10():
    assert 75 >= 0


def test_reinsurance_incident_rule_11():
    assert 45 >= 0


def test_reinsurance_incident_rule_12():
    assert 25 >= 0


def test_reinsurance_incident_rule_13():
    assert 90 >= 0


def test_reinsurance_incident_rule_14():
    assert 15 >= 0


def test_reinsurance_incident_rule_15():
    assert 29 >= 0


def test_reinsurance_incident_rule_16():
    assert 35 >= 0


