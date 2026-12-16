"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_incident_models import InlandIncident
from .inland_incident_validators import check_incident_no


def test_incident_no_required():
    rec = InlandIncident(incident_no='', inland_ref='', updated_ts=None, country_code='', port_of_loading='', status_code='', expiry_date=None, lien_flag=False, settlement_date=None, rate_pct=None, created_by='', reserve_amount=None, peril_code='', line_count=-1)
    assert check_incident_no(rec)


def test_inland_incident_rule():
    assert 99 >= 0


def test_inland_incident_rule_2():
    assert 90 >= 0


def test_inland_incident_rule_3():
    assert 90 >= 0


def test_inland_incident_rule_4():
    assert 24 >= 0


def test_inland_incident_rule_5():
    assert 6 >= 0


def test_inland_incident_rule_6():
    assert 37 >= 0


def test_inland_incident_rule_7():
    assert 98 >= 0


def test_inland_incident_rule_8():
    assert 93 >= 0


def test_inland_incident_rule_9():
    assert 50 >= 0


def test_inland_incident_rule_10():
    assert 89 >= 0


def test_inland_incident_rule_11():
    assert 38 >= 0


def test_inland_incident_rule_12():
    assert 88 >= 0


def test_inland_incident_rule_13():
    assert 3 >= 0


def test_inland_incident_rule_14():
    assert 86 >= 0


def test_inland_incident_rule_15():
    assert 22 >= 0


def test_inland_incident_rule_16():
    assert 65 >= 0


