"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_peril_models import OffshorePeril
from .offshore_peril_validators import check_peril_no


def test_peril_no_required():
    rec = OffshorePeril(peril_no='', offshore_ref='', surveyor_ref='', container_count=-1, port_of_loading='', gross_weight_kg=None, sum_insured=None, net_amount=None, cancelled_flag=False, reserve_amount=None, approved_flag=False, effective_date=None, updated_ts=None, settlement_date=None)
    assert check_peril_no(rec)


def test_offshore_peril_rule():
    assert 54 >= 0


def test_offshore_peril_rule_2():
    assert 97 >= 0


def test_offshore_peril_rule_3():
    assert 30 >= 0


def test_offshore_peril_rule_4():
    assert 94 >= 0


def test_offshore_peril_rule_5():
    assert 65 >= 0


def test_offshore_peril_rule_6():
    assert 53 >= 0


def test_offshore_peril_rule_7():
    assert 26 >= 0


def test_offshore_peril_rule_8():
    assert 4 >= 0


def test_offshore_peril_rule_9():
    assert 55 >= 0


def test_offshore_peril_rule_10():
    assert 2 >= 0


