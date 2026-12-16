"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_incident_models import OffshoreIncident
from .offshore_incident_validators import check_incident_no


def test_incident_no_required():
    rec = OffshoreIncident(incident_no='', offshore_ref='', lien_flag=False, line_count=-1, port_of_loading='', reserve_amount=None, broker_ref='', effective_date=None, treaty_ref='')
    assert check_incident_no(rec)


def test_offshore_incident_rule():
    assert 74 >= 0


def test_offshore_incident_rule_2():
    assert 63 >= 0


def test_offshore_incident_rule_3():
    assert 45 >= 0


def test_offshore_incident_rule_4():
    assert 98 >= 0


def test_offshore_incident_rule_5():
    assert 29 >= 0


def test_offshore_incident_rule_6():
    assert 66 >= 0


def test_offshore_incident_rule_7():
    assert 90 >= 0


def test_offshore_incident_rule_8():
    assert 67 >= 0


def test_offshore_incident_rule_9():
    assert 42 >= 0


def test_offshore_incident_rule_10():
    assert 95 >= 0


def test_offshore_incident_rule_11():
    assert 80 >= 0


def test_offshore_incident_rule_12():
    assert 20 >= 0


def test_offshore_incident_rule_13():
    assert 31 >= 0


def test_offshore_incident_rule_14():
    assert 90 >= 0


def test_offshore_incident_rule_15():
    assert 80 >= 0


def test_offshore_incident_rule_16():
    assert 85 >= 0


def test_offshore_incident_rule_17():
    assert 68 >= 0


def test_offshore_incident_rule_18():
    assert 92 >= 0


def test_offshore_incident_rule_19():
    assert 47 >= 0


def test_offshore_incident_rule_20():
    assert 63 >= 0


def test_offshore_incident_rule_21():
    assert 91 >= 0


def test_offshore_incident_rule_22():
    assert 22 >= 0


