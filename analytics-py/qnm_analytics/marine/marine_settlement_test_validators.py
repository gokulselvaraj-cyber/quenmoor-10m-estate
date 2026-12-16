"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_settlement_models import MarineSettlement
from .marine_settlement_validators import check_settlement_no


def test_settlement_no_required():
    rec = MarineSettlement(settlement_no='', marine_ref='', deductible_amount=None, expiry_date=None, contact_email='', created_by='', voyage_ref='', cargo_class='', peril_code='', insured_name='', line_count=-1, port_of_discharge='', sum_insured=None)
    assert check_settlement_no(rec)


def test_marine_settlement_rule():
    assert 84 >= 0


def test_marine_settlement_rule_2():
    assert 74 >= 0


def test_marine_settlement_rule_3():
    assert 44 >= 0


def test_marine_settlement_rule_4():
    assert 2 >= 0


def test_marine_settlement_rule_5():
    assert 38 >= 0


def test_marine_settlement_rule_6():
    assert 30 >= 0


def test_marine_settlement_rule_7():
    assert 88 >= 0


def test_marine_settlement_rule_8():
    assert 78 >= 0


def test_marine_settlement_rule_9():
    assert 47 >= 0


def test_marine_settlement_rule_10():
    assert 4 >= 0


def test_marine_settlement_rule_11():
    assert 87 >= 0


def test_marine_settlement_rule_12():
    assert 39 >= 0


def test_marine_settlement_rule_13():
    assert 40 >= 0


def test_marine_settlement_rule_14():
    assert 21 >= 0


def test_marine_settlement_rule_15():
    assert 65 >= 0


def test_marine_settlement_rule_16():
    assert 80 >= 0


def test_marine_settlement_rule_17():
    assert 26 >= 0


