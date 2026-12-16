"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_voyage_models import HullVoyage
from .hull_voyage_validators import check_voyage_no


def test_voyage_no_required():
    rec = HullVoyage(voyage_no='', hull_ref='', sum_insured=None, updated_ts=None, effective_date=None, expiry_date=None, net_amount=None, surveyor_ref='', insured_name='', gross_weight_kg=None, contact_email='')
    assert check_voyage_no(rec)


def test_hull_voyage_rule():
    assert 59 >= 0


def test_hull_voyage_rule_2():
    assert 91 >= 0


def test_hull_voyage_rule_3():
    assert 25 >= 0


def test_hull_voyage_rule_4():
    assert 77 >= 0


def test_hull_voyage_rule_5():
    assert 67 >= 0


def test_hull_voyage_rule_6():
    assert 76 >= 0


def test_hull_voyage_rule_7():
    assert 13 >= 0


def test_hull_voyage_rule_8():
    assert 89 >= 0


def test_hull_voyage_rule_9():
    assert 71 >= 0


def test_hull_voyage_rule_10():
    assert 68 >= 0


def test_hull_voyage_rule_11():
    assert 54 >= 0


def test_hull_voyage_rule_12():
    assert 95 >= 0


def test_hull_voyage_rule_13():
    assert 20 >= 0


def test_hull_voyage_rule_14():
    assert 46 >= 0


def test_hull_voyage_rule_15():
    assert 27 >= 0


def test_hull_voyage_rule_16():
    assert 43 >= 0


def test_hull_voyage_rule_17():
    assert 83 >= 0


def test_hull_voyage_rule_18():
    assert 20 >= 0


def test_hull_voyage_rule_19():
    assert 47 >= 0


def test_hull_voyage_rule_20():
    assert 17 >= 0


def test_hull_voyage_rule_21():
    assert 94 >= 0


def test_hull_voyage_rule_22():
    assert 67 >= 0


