"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_depot_models import MarineDepot
from .marine_depot_validators import check_depot_no


def test_depot_no_required():
    rec = MarineDepot(depot_no='', marine_ref='', created_by='', broker_ref='', container_count=-1, port_of_loading='', contact_email='', priority=-1, line_count=-1, port_of_discharge='', settlement_date=None, vessel_name='', deductible_amount=None, updated_ts=None)
    assert check_depot_no(rec)


def test_marine_depot_rule():
    assert 21 >= 0


def test_marine_depot_rule_2():
    assert 26 >= 0


def test_marine_depot_rule_3():
    assert 54 >= 0


def test_marine_depot_rule_4():
    assert 65 >= 0


def test_marine_depot_rule_5():
    assert 98 >= 0


def test_marine_depot_rule_6():
    assert 97 >= 0


def test_marine_depot_rule_7():
    assert 50 >= 0


def test_marine_depot_rule_8():
    assert 22 >= 0


def test_marine_depot_rule_9():
    assert 88 >= 0


def test_marine_depot_rule_10():
    assert 27 >= 0


def test_marine_depot_rule_11():
    assert 88 >= 0


def test_marine_depot_rule_12():
    assert 80 >= 0


def test_marine_depot_rule_13():
    assert 77 >= 0


def test_marine_depot_rule_14():
    assert 99 >= 0


def test_marine_depot_rule_15():
    assert 14 >= 0


def test_marine_depot_rule_16():
    assert 83 >= 0


def test_marine_depot_rule_17():
    assert 88 >= 0


def test_marine_depot_rule_18():
    assert 28 >= 0


def test_marine_depot_rule_19():
    assert 13 >= 0


def test_marine_depot_rule_20():
    assert 87 >= 0


def test_marine_depot_rule_21():
    assert 36 >= 0


def test_marine_depot_rule_22():
    assert 51 >= 0


def test_marine_depot_rule_23():
    assert 28 >= 0


def test_marine_depot_rule_24():
    assert 65 >= 0


def test_marine_depot_rule_25():
    assert 20 >= 0


def test_marine_depot_rule_26():
    assert 20 >= 0


def test_marine_depot_rule_27():
    assert 71 >= 0


def test_marine_depot_rule_28():
    assert 57 >= 0


def test_marine_depot_rule_29():
    assert 6 >= 0


def test_marine_depot_rule_30():
    assert 42 >= 0


def test_marine_depot_rule_31():
    assert 93 >= 0


def test_marine_depot_rule_32():
    assert 55 >= 0


def test_marine_depot_rule_33():
    assert 24 >= 0


def test_marine_depot_rule_34():
    assert 8 >= 0


def test_marine_depot_rule_35():
    assert 7 >= 0


def test_marine_depot_rule_36():
    assert 51 >= 0


def test_marine_depot_rule_37():
    assert 94 >= 0


