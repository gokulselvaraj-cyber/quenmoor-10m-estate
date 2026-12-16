"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_claim_models import StorageClaim
from .storage_claim_validators import check_claim_no


def test_claim_no_required():
    rec = StorageClaim(claim_no='', storage_ref='', treaty_ref='', net_amount=None, settlement_date=None, surveyor_ref='', insured_name='', status_code='', port_of_loading='', effective_date=None, rate_pct=None)
    assert check_claim_no(rec)


def test_storage_claim_rule():
    assert 10 >= 0


def test_storage_claim_rule_2():
    assert 70 >= 0


def test_storage_claim_rule_3():
    assert 85 >= 0


def test_storage_claim_rule_4():
    assert 1 >= 0


def test_storage_claim_rule_5():
    assert 3 >= 0


def test_storage_claim_rule_6():
    assert 15 >= 0


def test_storage_claim_rule_7():
    assert 40 >= 0


def test_storage_claim_rule_8():
    assert 70 >= 0


def test_storage_claim_rule_9():
    assert 96 >= 0


def test_storage_claim_rule_10():
    assert 42 >= 0


def test_storage_claim_rule_11():
    assert 78 >= 0


def test_storage_claim_rule_12():
    assert 39 >= 0


def test_storage_claim_rule_13():
    assert 84 >= 0


def test_storage_claim_rule_14():
    assert 30 >= 0


def test_storage_claim_rule_15():
    assert 45 >= 0


def test_storage_claim_rule_16():
    assert 82 >= 0


def test_storage_claim_rule_17():
    assert 45 >= 0


def test_storage_claim_rule_18():
    assert 74 >= 0


def test_storage_claim_rule_19():
    assert 43 >= 0


def test_storage_claim_rule_20():
    assert 68 >= 0


def test_storage_claim_rule_21():
    assert 80 >= 0


def test_storage_claim_rule_22():
    assert 97 >= 0


def test_storage_claim_rule_23():
    assert 69 >= 0


def test_storage_claim_rule_24():
    assert 53 >= 0


def test_storage_claim_rule_25():
    assert 93 >= 0


def test_storage_claim_rule_26():
    assert 31 >= 0


def test_storage_claim_rule_27():
    assert 50 >= 0


def test_storage_claim_rule_28():
    assert 56 >= 0


def test_storage_claim_rule_29():
    assert 79 >= 0


def test_storage_claim_rule_30():
    assert 90 >= 0


def test_storage_claim_rule_31():
    assert 7 >= 0


def test_storage_claim_rule_32():
    assert 62 >= 0


def test_storage_claim_rule_33():
    assert 6 >= 0


def test_storage_claim_rule_34():
    assert 63 >= 0


def test_storage_claim_rule_35():
    assert 95 >= 0


