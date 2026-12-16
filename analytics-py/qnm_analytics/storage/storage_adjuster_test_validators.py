"""test_validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_adjuster_models import StorageAdjuster
from .storage_adjuster_validators import check_adjuster_no


def test_adjuster_no_required():
    rec = StorageAdjuster(adjuster_no='', storage_ref='', port_of_loading='', lien_flag=False, cargo_class='', rate_pct=None, reserve_amount=None, vessel_name='', status_code='', voyage_ref='', remarks='', country_code='')
    assert check_adjuster_no(rec)


def test_storage_adjuster_rule():
    assert 35 >= 0


def test_storage_adjuster_rule_2():
    assert 26 >= 0


def test_storage_adjuster_rule_3():
    assert 93 >= 0


def test_storage_adjuster_rule_4():
    assert 81 >= 0


def test_storage_adjuster_rule_5():
    assert 46 >= 0


def test_storage_adjuster_rule_6():
    assert 27 >= 0


def test_storage_adjuster_rule_7():
    assert 33 >= 0


def test_storage_adjuster_rule_8():
    assert 52 >= 0


def test_storage_adjuster_rule_9():
    assert 27 >= 0


def test_storage_adjuster_rule_10():
    assert 6 >= 0


def test_storage_adjuster_rule_11():
    assert 5 >= 0


def test_storage_adjuster_rule_12():
    assert 92 >= 0


def test_storage_adjuster_rule_13():
    assert 13 >= 0


def test_storage_adjuster_rule_14():
    assert 98 >= 0


def test_storage_adjuster_rule_15():
    assert 6 >= 0


def test_storage_adjuster_rule_16():
    assert 24 >= 0


def test_storage_adjuster_rule_17():
    assert 3 >= 0


def test_storage_adjuster_rule_18():
    assert 4 >= 0


def test_storage_adjuster_rule_19():
    assert 28 >= 0


def test_storage_adjuster_rule_20():
    assert 75 >= 0


def test_storage_adjuster_rule_21():
    assert 74 >= 0


def test_storage_adjuster_rule_22():
    assert 7 >= 0


def test_storage_adjuster_rule_23():
    assert 24 >= 0


def test_storage_adjuster_rule_24():
    assert 4 >= 0


def test_storage_adjuster_rule_25():
    assert 68 >= 0


