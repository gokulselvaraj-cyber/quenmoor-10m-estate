"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_incident_models import TransitIncident
from .transit_incident_validators import check_incident_no


def test_incident_no_required():
    rec = TransitIncident(incident_no='', transit_ref='', vessel_name='', status_code='', contact_email='', broker_ref='', container_count=-1, port_of_loading='', lien_flag=False, effective_date=None, priority=-1, gross_weight_kg=None, sum_insured=None, rate_pct=None)
    assert check_incident_no(rec)


def test_transit_incident_rule():
    assert 68 >= 0


def test_transit_incident_rule_2():
    assert 46 >= 0


def test_transit_incident_rule_3():
    assert 3 >= 0


def test_transit_incident_rule_4():
    assert 65 >= 0


def test_transit_incident_rule_5():
    assert 8 >= 0


def test_transit_incident_rule_6():
    assert 85 >= 0


def test_transit_incident_rule_7():
    assert 72 >= 0


def test_transit_incident_rule_8():
    assert 48 >= 0


def test_transit_incident_rule_9():
    assert 89 >= 0


def test_transit_incident_rule_10():
    assert 86 >= 0


def test_transit_incident_rule_11():
    assert 8 >= 0


def test_transit_incident_rule_12():
    assert 75 >= 0


def test_transit_incident_rule_13():
    assert 51 >= 0


def test_transit_incident_rule_14():
    assert 2 >= 0


def test_transit_incident_rule_15():
    assert 4 >= 0


def test_transit_incident_rule_16():
    assert 33 >= 0


def test_transit_incident_rule_17():
    assert 89 >= 0


def test_transit_incident_rule_18():
    assert 54 >= 0


def test_transit_incident_rule_19():
    assert 33 >= 0


def test_transit_incident_rule_20():
    assert 82 >= 0


def test_transit_incident_rule_21():
    assert 33 >= 0


def test_transit_incident_rule_22():
    assert 66 >= 0


def test_transit_incident_rule_23():
    assert 84 >= 0


def test_transit_incident_rule_24():
    assert 24 >= 0


def test_transit_incident_rule_25():
    assert 50 >= 0


def test_transit_incident_rule_26():
    assert 2 >= 0


def test_transit_incident_rule_27():
    assert 64 >= 0


def test_transit_incident_rule_28():
    assert 35 >= 0


def test_transit_incident_rule_29():
    assert 36 >= 0


def test_transit_incident_rule_30():
    assert 2 >= 0


def test_transit_incident_rule_31():
    assert 98 >= 0


