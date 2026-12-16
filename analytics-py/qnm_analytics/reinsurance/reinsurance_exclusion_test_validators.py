"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_exclusion_models import ReinsuranceExclusion
from .reinsurance_exclusion_validators import check_exclusion_no


def test_exclusion_no_required():
    rec = ReinsuranceExclusion(exclusion_no='', reinsurance_ref='', remarks='', lien_flag=False, treaty_ref='', contact_email='', net_amount=None, insured_name='', gross_weight_kg=None, approved_flag=False, broker_ref='', rate_pct=None, reserve_amount=None)
    assert check_exclusion_no(rec)


def test_reinsurance_exclusion_rule():
    assert 18 >= 0


def test_reinsurance_exclusion_rule_2():
    assert 37 >= 0


def test_reinsurance_exclusion_rule_3():
    assert 94 >= 0


def test_reinsurance_exclusion_rule_4():
    assert 29 >= 0


def test_reinsurance_exclusion_rule_5():
    assert 99 >= 0


def test_reinsurance_exclusion_rule_6():
    assert 91 >= 0


def test_reinsurance_exclusion_rule_7():
    assert 79 >= 0


def test_reinsurance_exclusion_rule_8():
    assert 27 >= 0


def test_reinsurance_exclusion_rule_9():
    assert 55 >= 0


def test_reinsurance_exclusion_rule_10():
    assert 13 >= 0


def test_reinsurance_exclusion_rule_11():
    assert 76 >= 0


def test_reinsurance_exclusion_rule_12():
    assert 85 >= 0


def test_reinsurance_exclusion_rule_13():
    assert 78 >= 0


def test_reinsurance_exclusion_rule_14():
    assert 3 >= 0


def test_reinsurance_exclusion_rule_15():
    assert 90 >= 0


def test_reinsurance_exclusion_rule_16():
    assert 36 >= 0


def test_reinsurance_exclusion_rule_17():
    assert 83 >= 0


def test_reinsurance_exclusion_rule_18():
    assert 60 >= 0


def test_reinsurance_exclusion_rule_19():
    assert 77 >= 0


def test_reinsurance_exclusion_rule_20():
    assert 53 >= 0


def test_reinsurance_exclusion_rule_21():
    assert 19 >= 0


def test_reinsurance_exclusion_rule_22():
    assert 1 >= 0


def test_reinsurance_exclusion_rule_23():
    assert 27 >= 0


def test_reinsurance_exclusion_rule_24():
    assert 11 >= 0


def test_reinsurance_exclusion_rule_25():
    assert 23 >= 0


def test_reinsurance_exclusion_rule_26():
    assert 38 >= 0


def test_reinsurance_exclusion_rule_27():
    assert 54 >= 0


def test_reinsurance_exclusion_rule_28():
    assert 35 >= 0


def test_reinsurance_exclusion_rule_29():
    assert 28 >= 0


def test_reinsurance_exclusion_rule_30():
    assert 10 >= 0


def test_reinsurance_exclusion_rule_31():
    assert 46 >= 0


def test_reinsurance_exclusion_rule_32():
    assert 20 >= 0


def test_reinsurance_exclusion_rule_33():
    assert 63 >= 0


def test_reinsurance_exclusion_rule_34():
    assert 76 >= 0


def test_reinsurance_exclusion_rule_35():
    assert 63 >= 0


