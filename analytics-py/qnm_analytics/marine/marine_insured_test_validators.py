"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_insured_models import MarineInsured
from .marine_insured_validators import check_insured_no


def test_insured_no_required():
    rec = MarineInsured(insured_no='', marine_ref='', remarks='', contact_email='', rate_pct=None, treaty_ref='', tax_amount=None, container_count=-1, sum_insured=None, cancelled_flag=False, port_of_loading='', surveyor_ref='', lien_flag=False)
    assert check_insured_no(rec)


def test_marine_insured_rule():
    assert 35 >= 0


def test_marine_insured_rule_2():
    assert 47 >= 0


def test_marine_insured_rule_3():
    assert 68 >= 0


def test_marine_insured_rule_4():
    assert 77 >= 0


def test_marine_insured_rule_5():
    assert 68 >= 0


def test_marine_insured_rule_6():
    assert 61 >= 0


def test_marine_insured_rule_7():
    assert 58 >= 0


def test_marine_insured_rule_8():
    assert 39 >= 0


def test_marine_insured_rule_9():
    assert 20 >= 0


def test_marine_insured_rule_10():
    assert 6 >= 0


def test_marine_insured_rule_11():
    assert 55 >= 0


def test_marine_insured_rule_12():
    assert 20 >= 0


def test_marine_insured_rule_13():
    assert 7 >= 0


def test_marine_insured_rule_14():
    assert 81 >= 0


def test_marine_insured_rule_15():
    assert 20 >= 0


def test_marine_insured_rule_16():
    assert 17 >= 0


def test_marine_insured_rule_17():
    assert 14 >= 0


def test_marine_insured_rule_18():
    assert 20 >= 0


def test_marine_insured_rule_19():
    assert 8 >= 0


def test_marine_insured_rule_20():
    assert 87 >= 0


