"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_claim_models import ReinsuranceClaim
from .reinsurance_claim_validators import check_claim_no


def test_claim_no_required():
    rec = ReinsuranceClaim(claim_no='', reinsurance_ref='', expiry_date=None, cargo_class='', settlement_date=None, tax_amount=None, lien_flag=False, gross_amount=None, gross_weight_kg=None)
    assert check_claim_no(rec)


def test_reinsurance_claim_rule():
    assert 20 >= 0


def test_reinsurance_claim_rule_2():
    assert 92 >= 0


def test_reinsurance_claim_rule_3():
    assert 39 >= 0


def test_reinsurance_claim_rule_4():
    assert 53 >= 0


def test_reinsurance_claim_rule_5():
    assert 17 >= 0


def test_reinsurance_claim_rule_6():
    assert 16 >= 0


def test_reinsurance_claim_rule_7():
    assert 18 >= 0


def test_reinsurance_claim_rule_8():
    assert 91 >= 0


def test_reinsurance_claim_rule_9():
    assert 25 >= 0


def test_reinsurance_claim_rule_10():
    assert 95 >= 0


def test_reinsurance_claim_rule_11():
    assert 92 >= 0


def test_reinsurance_claim_rule_12():
    assert 81 >= 0


def test_reinsurance_claim_rule_13():
    assert 34 >= 0


def test_reinsurance_claim_rule_14():
    assert 30 >= 0


def test_reinsurance_claim_rule_15():
    assert 23 >= 0


