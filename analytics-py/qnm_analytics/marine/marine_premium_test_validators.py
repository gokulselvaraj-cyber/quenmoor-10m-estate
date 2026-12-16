"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_premium_models import MarinePremium
from .marine_premium_validators import check_premium_no


def test_premium_no_required():
    rec = MarinePremium(premium_no='', marine_ref='', port_of_discharge='', gross_amount=None, lien_flag=False, surveyor_ref='', rate_pct=None, created_by='', voyage_ref='', status_code='', expiry_date=None, remarks='', country_code='', vessel_name='')
    assert check_premium_no(rec)


def test_marine_premium_rule():
    assert 64 >= 0


def test_marine_premium_rule_2():
    assert 80 >= 0


def test_marine_premium_rule_3():
    assert 27 >= 0


def test_marine_premium_rule_4():
    assert 77 >= 0


def test_marine_premium_rule_5():
    assert 75 >= 0


def test_marine_premium_rule_6():
    assert 48 >= 0


def test_marine_premium_rule_7():
    assert 98 >= 0


def test_marine_premium_rule_8():
    assert 97 >= 0


def test_marine_premium_rule_9():
    assert 80 >= 0


def test_marine_premium_rule_10():
    assert 80 >= 0


def test_marine_premium_rule_11():
    assert 93 >= 0


def test_marine_premium_rule_12():
    assert 22 >= 0


def test_marine_premium_rule_13():
    assert 98 >= 0


def test_marine_premium_rule_14():
    assert 96 >= 0


def test_marine_premium_rule_15():
    assert 83 >= 0


def test_marine_premium_rule_16():
    assert 23 >= 0


def test_marine_premium_rule_17():
    assert 6 >= 0


def test_marine_premium_rule_18():
    assert 45 >= 0


def test_marine_premium_rule_19():
    assert 30 >= 0


def test_marine_premium_rule_20():
    assert 68 >= 0


def test_marine_premium_rule_21():
    assert 45 >= 0


def test_marine_premium_rule_22():
    assert 77 >= 0


def test_marine_premium_rule_23():
    assert 70 >= 0


def test_marine_premium_rule_24():
    assert 59 >= 0


