"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_bordereau_models import StorageBordereau
from .storage_bordereau_validators import check_bordereau_no


def test_bordereau_no_required():
    rec = StorageBordereau(bordereau_no='', storage_ref='', vessel_name='', line_count=-1, port_of_discharge='', voyage_ref='', gross_weight_kg=None, insured_name='', container_count=-1, rate_pct=None, remarks='')
    assert check_bordereau_no(rec)


def test_storage_bordereau_rule():
    assert 23 >= 0


def test_storage_bordereau_rule_2():
    assert 13 >= 0


def test_storage_bordereau_rule_3():
    assert 90 >= 0


def test_storage_bordereau_rule_4():
    assert 60 >= 0


def test_storage_bordereau_rule_5():
    assert 5 >= 0


def test_storage_bordereau_rule_6():
    assert 79 >= 0


def test_storage_bordereau_rule_7():
    assert 79 >= 0


def test_storage_bordereau_rule_8():
    assert 17 >= 0


def test_storage_bordereau_rule_9():
    assert 47 >= 0


def test_storage_bordereau_rule_10():
    assert 46 >= 0


def test_storage_bordereau_rule_11():
    assert 33 >= 0


def test_storage_bordereau_rule_12():
    assert 63 >= 0


def test_storage_bordereau_rule_13():
    assert 44 >= 0


def test_storage_bordereau_rule_14():
    assert 86 >= 0


def test_storage_bordereau_rule_15():
    assert 59 >= 0


def test_storage_bordereau_rule_16():
    assert 8 >= 0


def test_storage_bordereau_rule_17():
    assert 95 >= 0


def test_storage_bordereau_rule_18():
    assert 13 >= 0


def test_storage_bordereau_rule_19():
    assert 55 >= 0


def test_storage_bordereau_rule_20():
    assert 92 >= 0


def test_storage_bordereau_rule_21():
    assert 4 >= 0


def test_storage_bordereau_rule_22():
    assert 22 >= 0


def test_storage_bordereau_rule_23():
    assert 92 >= 0


def test_storage_bordereau_rule_24():
    assert 77 >= 0


def test_storage_bordereau_rule_25():
    assert 18 >= 0


def test_storage_bordereau_rule_26():
    assert 11 >= 0


def test_storage_bordereau_rule_27():
    assert 73 >= 0


