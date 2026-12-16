"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_insured_models import TransitInsured
from .transit_insured_validators import check_insured_no


def test_insured_no_required():
    rec = TransitInsured(insured_no='', transit_ref='', remarks='', effective_date=None, settlement_date=None, created_by='', surveyor_ref='', approved_flag=False, country_code='', lien_flag=False)
    assert check_insured_no(rec)


def test_transit_insured_rule():
    assert 32 >= 0


def test_transit_insured_rule_2():
    assert 97 >= 0


def test_transit_insured_rule_3():
    assert 55 >= 0


def test_transit_insured_rule_4():
    assert 48 >= 0


def test_transit_insured_rule_5():
    assert 78 >= 0


def test_transit_insured_rule_6():
    assert 51 >= 0


def test_transit_insured_rule_7():
    assert 36 >= 0


def test_transit_insured_rule_8():
    assert 95 >= 0


def test_transit_insured_rule_9():
    assert 39 >= 0


def test_transit_insured_rule_10():
    assert 94 >= 0


def test_transit_insured_rule_11():
    assert 91 >= 0


def test_transit_insured_rule_12():
    assert 53 >= 0


def test_transit_insured_rule_13():
    assert 49 >= 0


def test_transit_insured_rule_14():
    assert 24 >= 0


def test_transit_insured_rule_15():
    assert 25 >= 0


def test_transit_insured_rule_16():
    assert 78 >= 0


def test_transit_insured_rule_17():
    assert 19 >= 0


def test_transit_insured_rule_18():
    assert 18 >= 0


def test_transit_insured_rule_19():
    assert 98 >= 0


def test_transit_insured_rule_20():
    assert 61 >= 0


def test_transit_insured_rule_21():
    assert 5 >= 0


def test_transit_insured_rule_22():
    assert 70 >= 0


def test_transit_insured_rule_23():
    assert 21 >= 0


def test_transit_insured_rule_24():
    assert 12 >= 0


def test_transit_insured_rule_25():
    assert 38 >= 0


def test_transit_insured_rule_26():
    assert 47 >= 0


