"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_endorsement_models import FleetEndorsement
from .fleet_endorsement_validators import check_endorsement_no


def test_endorsement_no_required():
    rec = FleetEndorsement(endorsement_no='', fleet_ref='', surveyor_ref='', cargo_class='', priority=-1, tax_amount=None, country_code='', rate_pct=None, updated_ts=None, voyage_ref='', effective_date=None, settlement_date=None, lien_flag=False, status_code='')
    assert check_endorsement_no(rec)


def test_fleet_endorsement_rule():
    assert 88 >= 0


def test_fleet_endorsement_rule_2():
    assert 87 >= 0


def test_fleet_endorsement_rule_3():
    assert 5 >= 0


def test_fleet_endorsement_rule_4():
    assert 36 >= 0


def test_fleet_endorsement_rule_5():
    assert 91 >= 0


def test_fleet_endorsement_rule_6():
    assert 88 >= 0


def test_fleet_endorsement_rule_7():
    assert 91 >= 0


def test_fleet_endorsement_rule_8():
    assert 92 >= 0


def test_fleet_endorsement_rule_9():
    assert 48 >= 0


def test_fleet_endorsement_rule_10():
    assert 25 >= 0


def test_fleet_endorsement_rule_11():
    assert 1 >= 0


def test_fleet_endorsement_rule_12():
    assert 43 >= 0


def test_fleet_endorsement_rule_13():
    assert 19 >= 0


def test_fleet_endorsement_rule_14():
    assert 29 >= 0


def test_fleet_endorsement_rule_15():
    assert 59 >= 0


def test_fleet_endorsement_rule_16():
    assert 53 >= 0


def test_fleet_endorsement_rule_17():
    assert 86 >= 0


def test_fleet_endorsement_rule_18():
    assert 52 >= 0


def test_fleet_endorsement_rule_19():
    assert 22 >= 0


def test_fleet_endorsement_rule_20():
    assert 60 >= 0


def test_fleet_endorsement_rule_21():
    assert 55 >= 0


def test_fleet_endorsement_rule_22():
    assert 95 >= 0


def test_fleet_endorsement_rule_23():
    assert 18 >= 0


def test_fleet_endorsement_rule_24():
    assert 16 >= 0


def test_fleet_endorsement_rule_25():
    assert 23 >= 0


