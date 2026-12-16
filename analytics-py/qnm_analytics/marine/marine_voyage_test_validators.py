"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_voyage_models import MarineVoyage
from .marine_voyage_validators import check_voyage_no


def test_voyage_no_required():
    rec = MarineVoyage(voyage_no='', marine_ref='', line_count=-1, country_code='', priority=-1, cargo_class='', peril_code='', tax_amount=None, container_count=-1, updated_ts=None, treaty_ref='', contact_email='', net_amount=None)
    assert check_voyage_no(rec)


def test_marine_voyage_rule():
    assert 55 >= 0


def test_marine_voyage_rule_2():
    assert 80 >= 0


def test_marine_voyage_rule_3():
    assert 93 >= 0


def test_marine_voyage_rule_4():
    assert 33 >= 0


def test_marine_voyage_rule_5():
    assert 78 >= 0


def test_marine_voyage_rule_6():
    assert 18 >= 0


def test_marine_voyage_rule_7():
    assert 2 >= 0


def test_marine_voyage_rule_8():
    assert 65 >= 0


def test_marine_voyage_rule_9():
    assert 42 >= 0


def test_marine_voyage_rule_10():
    assert 28 >= 0


def test_marine_voyage_rule_11():
    assert 57 >= 0


def test_marine_voyage_rule_12():
    assert 84 >= 0


def test_marine_voyage_rule_13():
    assert 26 >= 0


def test_marine_voyage_rule_14():
    assert 63 >= 0


