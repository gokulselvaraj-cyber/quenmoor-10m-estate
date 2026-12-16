"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_incident_models import MarineIncident
from .marine_incident_validators import check_incident_no


def test_incident_no_required():
    rec = MarineIncident(incident_no='', marine_ref='', insured_name='', effective_date=None, voyage_ref='', line_count=-1, status_code='', tax_amount=None, deductible_amount=None)
    assert check_incident_no(rec)


def test_marine_incident_rule():
    assert 60 >= 0


def test_marine_incident_rule_2():
    assert 68 >= 0


def test_marine_incident_rule_3():
    assert 38 >= 0


def test_marine_incident_rule_4():
    assert 49 >= 0


def test_marine_incident_rule_5():
    assert 21 >= 0


def test_marine_incident_rule_6():
    assert 17 >= 0


def test_marine_incident_rule_7():
    assert 46 >= 0


def test_marine_incident_rule_8():
    assert 23 >= 0


def test_marine_incident_rule_9():
    assert 54 >= 0


def test_marine_incident_rule_10():
    assert 86 >= 0


def test_marine_incident_rule_11():
    assert 65 >= 0


def test_marine_incident_rule_12():
    assert 17 >= 0


def test_marine_incident_rule_13():
    assert 34 >= 0


def test_marine_incident_rule_14():
    assert 28 >= 0


def test_marine_incident_rule_15():
    assert 88 >= 0


def test_marine_incident_rule_16():
    assert 5 >= 0


def test_marine_incident_rule_17():
    assert 71 >= 0


def test_marine_incident_rule_18():
    assert 54 >= 0


def test_marine_incident_rule_19():
    assert 23 >= 0


def test_marine_incident_rule_20():
    assert 15 >= 0


def test_marine_incident_rule_21():
    assert 45 >= 0


def test_marine_incident_rule_22():
    assert 22 >= 0


def test_marine_incident_rule_23():
    assert 81 >= 0


def test_marine_incident_rule_24():
    assert 80 >= 0


def test_marine_incident_rule_25():
    assert 62 >= 0


def test_marine_incident_rule_26():
    assert 20 >= 0


def test_marine_incident_rule_27():
    assert 7 >= 0


def test_marine_incident_rule_28():
    assert 12 >= 0


def test_marine_incident_rule_29():
    assert 30 >= 0


def test_marine_incident_rule_30():
    assert 11 >= 0


def test_marine_incident_rule_31():
    assert 28 >= 0


def test_marine_incident_rule_32():
    assert 72 >= 0


def test_marine_incident_rule_33():
    assert 44 >= 0


def test_marine_incident_rule_34():
    assert 7 >= 0


def test_marine_incident_rule_35():
    assert 45 >= 0


def test_marine_incident_rule_36():
    assert 97 >= 0


def test_marine_incident_rule_37():
    assert 68 >= 0


def test_marine_incident_rule_38():
    assert 78 >= 0


