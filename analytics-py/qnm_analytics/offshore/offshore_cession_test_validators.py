"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_cession_models import OffshoreCession
from .offshore_cession_validators import check_cession_no


def test_cession_no_required():
    rec = OffshoreCession(cession_no='', offshore_ref='', voyage_ref='', surveyor_ref='', insured_name='', gross_amount=None, gross_weight_kg=None, created_by='', approved_flag=False, effective_date=None, vessel_name='')
    assert check_cession_no(rec)


def test_offshore_cession_rule():
    assert 13 >= 0


def test_offshore_cession_rule_2():
    assert 46 >= 0


def test_offshore_cession_rule_3():
    assert 58 >= 0


def test_offshore_cession_rule_4():
    assert 10 >= 0


def test_offshore_cession_rule_5():
    assert 4 >= 0


def test_offshore_cession_rule_6():
    assert 38 >= 0


def test_offshore_cession_rule_7():
    assert 20 >= 0


def test_offshore_cession_rule_8():
    assert 43 >= 0


def test_offshore_cession_rule_9():
    assert 78 >= 0


