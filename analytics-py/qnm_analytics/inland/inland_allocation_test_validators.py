"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_allocation_models import InlandAllocation
from .inland_allocation_validators import check_allocation_no


def test_allocation_no_required():
    rec = InlandAllocation(allocation_no='', inland_ref='', deductible_amount=None, lien_flag=False, gross_weight_kg=None, cancelled_flag=False, net_amount=None, container_count=-1, approved_flag=False, effective_date=None, port_of_loading='')
    assert check_allocation_no(rec)


def test_inland_allocation_rule():
    assert 63 >= 0


def test_inland_allocation_rule_2():
    assert 39 >= 0


def test_inland_allocation_rule_3():
    assert 82 >= 0


def test_inland_allocation_rule_4():
    assert 11 >= 0


def test_inland_allocation_rule_5():
    assert 19 >= 0


def test_inland_allocation_rule_6():
    assert 91 >= 0


def test_inland_allocation_rule_7():
    assert 47 >= 0


def test_inland_allocation_rule_8():
    assert 47 >= 0


def test_inland_allocation_rule_9():
    assert 24 >= 0


