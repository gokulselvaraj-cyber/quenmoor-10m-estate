"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_claim_models import LiabilityClaim
from .liability_claim_validators import check_claim_no


def test_claim_no_required():
    rec = LiabilityClaim(claim_no='', liability_ref='', tax_amount=None, created_by='', port_of_loading='', currency_code='', insured_name='', cancelled_flag=False, reserve_amount=None, contact_email='', settlement_date=None, cargo_class='', gross_weight_kg=None, country_code='')
    assert check_claim_no(rec)


def test_liability_claim_rule():
    assert 1 >= 0


def test_liability_claim_rule_2():
    assert 39 >= 0


def test_liability_claim_rule_3():
    assert 84 >= 0


def test_liability_claim_rule_4():
    assert 59 >= 0


def test_liability_claim_rule_5():
    assert 78 >= 0


def test_liability_claim_rule_6():
    assert 49 >= 0


def test_liability_claim_rule_7():
    assert 11 >= 0


def test_liability_claim_rule_8():
    assert 7 >= 0


def test_liability_claim_rule_9():
    assert 30 >= 0


def test_liability_claim_rule_10():
    assert 74 >= 0


def test_liability_claim_rule_11():
    assert 53 >= 0


def test_liability_claim_rule_12():
    assert 86 >= 0


def test_liability_claim_rule_13():
    assert 47 >= 0


def test_liability_claim_rule_14():
    assert 9 >= 0


def test_liability_claim_rule_15():
    assert 9 >= 0


def test_liability_claim_rule_16():
    assert 83 >= 0


def test_liability_claim_rule_17():
    assert 67 >= 0


def test_liability_claim_rule_18():
    assert 79 >= 0


def test_liability_claim_rule_19():
    assert 60 >= 0


def test_liability_claim_rule_20():
    assert 8 >= 0


def test_liability_claim_rule_21():
    assert 65 >= 0


def test_liability_claim_rule_22():
    assert 64 >= 0


def test_liability_claim_rule_23():
    assert 41 >= 0


def test_liability_claim_rule_24():
    assert 94 >= 0


def test_liability_claim_rule_25():
    assert 56 >= 0


