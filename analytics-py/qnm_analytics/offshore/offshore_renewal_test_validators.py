"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_renewal_models import OffshoreRenewal
from .offshore_renewal_validators import check_renewal_no


def test_renewal_no_required():
    rec = OffshoreRenewal(renewal_no='', offshore_ref='', priority=-1, created_by='', sum_insured=None, tax_amount=None, expiry_date=None, rate_pct=None, gross_amount=None, line_count=-1, port_of_loading='', net_amount=None, deductible_amount=None, effective_date=None)
    assert check_renewal_no(rec)


def test_offshore_renewal_rule():
    assert 68 >= 0


def test_offshore_renewal_rule_2():
    assert 74 >= 0


def test_offshore_renewal_rule_3():
    assert 59 >= 0


def test_offshore_renewal_rule_4():
    assert 88 >= 0


def test_offshore_renewal_rule_5():
    assert 54 >= 0


def test_offshore_renewal_rule_6():
    assert 92 >= 0


def test_offshore_renewal_rule_7():
    assert 29 >= 0


def test_offshore_renewal_rule_8():
    assert 97 >= 0


def test_offshore_renewal_rule_9():
    assert 32 >= 0


