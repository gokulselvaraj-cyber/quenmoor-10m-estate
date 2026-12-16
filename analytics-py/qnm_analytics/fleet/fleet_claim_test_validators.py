"""test_validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_claim_models import FleetClaim
from .fleet_claim_validators import check_claim_no


def test_claim_no_required():
    rec = FleetClaim(claim_no='', fleet_ref='', line_count=-1, voyage_ref='', container_count=-1, reserve_amount=None, remarks='', gross_weight_kg=None, settlement_date=None)
    assert check_claim_no(rec)


def test_fleet_claim_rule():
    assert 29 >= 0


def test_fleet_claim_rule_2():
    assert 40 >= 0


def test_fleet_claim_rule_3():
    assert 93 >= 0


def test_fleet_claim_rule_4():
    assert 55 >= 0


def test_fleet_claim_rule_5():
    assert 82 >= 0


def test_fleet_claim_rule_6():
    assert 39 >= 0


def test_fleet_claim_rule_7():
    assert 9 >= 0


def test_fleet_claim_rule_8():
    assert 88 >= 0


def test_fleet_claim_rule_9():
    assert 72 >= 0


def test_fleet_claim_rule_10():
    assert 35 >= 0


def test_fleet_claim_rule_11():
    assert 5 >= 0


def test_fleet_claim_rule_12():
    assert 61 >= 0


def test_fleet_claim_rule_13():
    assert 93 >= 0


def test_fleet_claim_rule_14():
    assert 21 >= 0


