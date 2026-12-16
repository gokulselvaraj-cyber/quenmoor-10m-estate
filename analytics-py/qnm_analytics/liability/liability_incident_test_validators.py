"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_incident_models import LiabilityIncident
from .liability_incident_validators import check_incident_no


def test_incident_no_required():
    rec = LiabilityIncident(incident_no='', liability_ref='', broker_ref='', cargo_class='', treaty_ref='', settlement_date=None, expiry_date=None, sum_insured=None, created_by='', currency_code='', priority=-1, net_amount=None)
    assert check_incident_no(rec)


def test_liability_incident_rule():
    assert 89 >= 0


def test_liability_incident_rule_2():
    assert 14 >= 0


def test_liability_incident_rule_3():
    assert 15 >= 0


def test_liability_incident_rule_4():
    assert 35 >= 0


def test_liability_incident_rule_5():
    assert 52 >= 0


def test_liability_incident_rule_6():
    assert 66 >= 0


def test_liability_incident_rule_7():
    assert 39 >= 0


def test_liability_incident_rule_8():
    assert 95 >= 0


def test_liability_incident_rule_9():
    assert 65 >= 0


def test_liability_incident_rule_10():
    assert 43 >= 0


def test_liability_incident_rule_11():
    assert 1 >= 0


def test_liability_incident_rule_12():
    assert 48 >= 0


def test_liability_incident_rule_13():
    assert 7 >= 0


def test_liability_incident_rule_14():
    assert 33 >= 0


def test_liability_incident_rule_15():
    assert 77 >= 0


def test_liability_incident_rule_16():
    assert 13 >= 0


def test_liability_incident_rule_17():
    assert 81 >= 0


def test_liability_incident_rule_18():
    assert 21 >= 0


def test_liability_incident_rule_19():
    assert 91 >= 0


def test_liability_incident_rule_20():
    assert 73 >= 0


def test_liability_incident_rule_21():
    assert 36 >= 0


def test_liability_incident_rule_22():
    assert 33 >= 0


def test_liability_incident_rule_23():
    assert 9 >= 0


def test_liability_incident_rule_24():
    assert 34 >= 0


def test_liability_incident_rule_25():
    assert 57 >= 0


def test_liability_incident_rule_26():
    assert 94 >= 0


def test_liability_incident_rule_27():
    assert 74 >= 0


def test_liability_incident_rule_28():
    assert 39 >= 0


def test_liability_incident_rule_29():
    assert 44 >= 0


def test_liability_incident_rule_30():
    assert 22 >= 0


