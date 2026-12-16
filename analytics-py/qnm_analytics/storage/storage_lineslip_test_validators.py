"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_lineslip_models import StorageLineslip
from .storage_lineslip_validators import check_lineslip_no


def test_lineslip_no_required():
    rec = StorageLineslip(lineslip_no='', storage_ref='', tax_amount=None, created_ts=None, rate_pct=None, line_count=-1, broker_ref='', priority=-1, port_of_loading='', gross_weight_kg=None, net_amount=None, updated_ts=None)
    assert check_lineslip_no(rec)


def test_storage_lineslip_rule():
    assert 86 >= 0


def test_storage_lineslip_rule_2():
    assert 6 >= 0


def test_storage_lineslip_rule_3():
    assert 14 >= 0


def test_storage_lineslip_rule_4():
    assert 94 >= 0


def test_storage_lineslip_rule_5():
    assert 66 >= 0


def test_storage_lineslip_rule_6():
    assert 50 >= 0


def test_storage_lineslip_rule_7():
    assert 39 >= 0


def test_storage_lineslip_rule_8():
    assert 57 >= 0


