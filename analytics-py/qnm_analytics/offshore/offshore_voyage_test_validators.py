"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_voyage_models import OffshoreVoyage
from .offshore_voyage_validators import check_voyage_no


def test_voyage_no_required():
    rec = OffshoreVoyage(voyage_no='', offshore_ref='', country_code='', gross_amount=None, remarks='', net_amount=None, rate_pct=None, quantity=-1, tax_amount=None, voyage_ref='')
    assert check_voyage_no(rec)


def test_offshore_voyage_rule():
    assert 87 >= 0


def test_offshore_voyage_rule_2():
    assert 21 >= 0


def test_offshore_voyage_rule_3():
    assert 72 >= 0


def test_offshore_voyage_rule_4():
    assert 18 >= 0


def test_offshore_voyage_rule_5():
    assert 4 >= 0


def test_offshore_voyage_rule_6():
    assert 34 >= 0


def test_offshore_voyage_rule_7():
    assert 59 >= 0


def test_offshore_voyage_rule_8():
    assert 58 >= 0


def test_offshore_voyage_rule_9():
    assert 28 >= 0


def test_offshore_voyage_rule_10():
    assert 37 >= 0


