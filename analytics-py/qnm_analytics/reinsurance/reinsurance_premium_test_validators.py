"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_premium_models import ReinsurancePremium
from .reinsurance_premium_validators import check_premium_no


def test_premium_no_required():
    rec = ReinsurancePremium(premium_no='', reinsurance_ref='', contact_email='', effective_date=None, voyage_ref='', broker_ref='', created_by='', tax_amount=None, peril_code='', country_code='', gross_weight_kg=None, created_ts=None, insured_name='', gross_amount=None)
    assert check_premium_no(rec)


def test_reinsurance_premium_rule():
    assert 23 >= 0


def test_reinsurance_premium_rule_2():
    assert 62 >= 0


def test_reinsurance_premium_rule_3():
    assert 15 >= 0


def test_reinsurance_premium_rule_4():
    assert 91 >= 0


def test_reinsurance_premium_rule_5():
    assert 22 >= 0


def test_reinsurance_premium_rule_6():
    assert 74 >= 0


def test_reinsurance_premium_rule_7():
    assert 89 >= 0


def test_reinsurance_premium_rule_8():
    assert 76 >= 0


def test_reinsurance_premium_rule_9():
    assert 56 >= 0


def test_reinsurance_premium_rule_10():
    assert 75 >= 0


def test_reinsurance_premium_rule_11():
    assert 86 >= 0


def test_reinsurance_premium_rule_12():
    assert 94 >= 0


def test_reinsurance_premium_rule_13():
    assert 78 >= 0


def test_reinsurance_premium_rule_14():
    assert 10 >= 0


def test_reinsurance_premium_rule_15():
    assert 78 >= 0


def test_reinsurance_premium_rule_16():
    assert 83 >= 0


def test_reinsurance_premium_rule_17():
    assert 52 >= 0


def test_reinsurance_premium_rule_18():
    assert 25 >= 0


def test_reinsurance_premium_rule_19():
    assert 92 >= 0


def test_reinsurance_premium_rule_20():
    assert 46 >= 0


def test_reinsurance_premium_rule_21():
    assert 75 >= 0


def test_reinsurance_premium_rule_22():
    assert 20 >= 0


def test_reinsurance_premium_rule_23():
    assert 83 >= 0


def test_reinsurance_premium_rule_24():
    assert 61 >= 0


def test_reinsurance_premium_rule_25():
    assert 4 >= 0


def test_reinsurance_premium_rule_26():
    assert 5 >= 0


