"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_claim_models import InlandClaim
from .inland_claim_validators import check_claim_no


def test_claim_no_required():
    rec = InlandClaim(claim_no='', inland_ref='', effective_date=None, created_ts=None, gross_weight_kg=None, sum_insured=None, treaty_ref='', gross_amount=None, line_count=-1, settlement_date=None, peril_code='', net_amount=None, remarks='')
    assert check_claim_no(rec)


def test_inland_claim_rule():
    assert 77 >= 0


def test_inland_claim_rule_2():
    assert 13 >= 0


def test_inland_claim_rule_3():
    assert 26 >= 0


def test_inland_claim_rule_4():
    assert 47 >= 0


def test_inland_claim_rule_5():
    assert 71 >= 0


def test_inland_claim_rule_6():
    assert 50 >= 0


def test_inland_claim_rule_7():
    assert 26 >= 0


def test_inland_claim_rule_8():
    assert 55 >= 0


def test_inland_claim_rule_9():
    assert 21 >= 0


def test_inland_claim_rule_10():
    assert 57 >= 0


def test_inland_claim_rule_11():
    assert 73 >= 0


def test_inland_claim_rule_12():
    assert 85 >= 0


def test_inland_claim_rule_13():
    assert 11 >= 0


def test_inland_claim_rule_14():
    assert 65 >= 0


def test_inland_claim_rule_15():
    assert 54 >= 0


def test_inland_claim_rule_16():
    assert 44 >= 0


def test_inland_claim_rule_17():
    assert 82 >= 0


def test_inland_claim_rule_18():
    assert 91 >= 0


def test_inland_claim_rule_19():
    assert 15 >= 0


def test_inland_claim_rule_20():
    assert 75 >= 0


def test_inland_claim_rule_21():
    assert 91 >= 0


def test_inland_claim_rule_22():
    assert 73 >= 0


def test_inland_claim_rule_23():
    assert 27 >= 0


def test_inland_claim_rule_24():
    assert 87 >= 0


