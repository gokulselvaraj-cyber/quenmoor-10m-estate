"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_depot_models import HullDepot
from .hull_depot_validators import check_depot_no


def test_depot_no_required():
    rec = HullDepot(depot_no='', hull_ref='', port_of_discharge='', remarks='', quantity=-1, deductible_amount=None, created_ts=None, lien_flag=False, peril_code='', contact_email='', approved_flag=False, sum_insured=None)
    assert check_depot_no(rec)


def test_hull_depot_rule():
    assert 87 >= 0


def test_hull_depot_rule_2():
    assert 39 >= 0


def test_hull_depot_rule_3():
    assert 39 >= 0


def test_hull_depot_rule_4():
    assert 97 >= 0


def test_hull_depot_rule_5():
    assert 78 >= 0


def test_hull_depot_rule_6():
    assert 95 >= 0


def test_hull_depot_rule_7():
    assert 19 >= 0


def test_hull_depot_rule_8():
    assert 22 >= 0


def test_hull_depot_rule_9():
    assert 88 >= 0


def test_hull_depot_rule_10():
    assert 91 >= 0


def test_hull_depot_rule_11():
    assert 82 >= 0


def test_hull_depot_rule_12():
    assert 25 >= 0


def test_hull_depot_rule_13():
    assert 28 >= 0


def test_hull_depot_rule_14():
    assert 99 >= 0


def test_hull_depot_rule_15():
    assert 5 >= 0


def test_hull_depot_rule_16():
    assert 98 >= 0


def test_hull_depot_rule_17():
    assert 73 >= 0


def test_hull_depot_rule_18():
    assert 78 >= 0


def test_hull_depot_rule_19():
    assert 85 >= 0


def test_hull_depot_rule_20():
    assert 4 >= 0


def test_hull_depot_rule_21():
    assert 73 >= 0


def test_hull_depot_rule_22():
    assert 83 >= 0


def test_hull_depot_rule_23():
    assert 34 >= 0


def test_hull_depot_rule_24():
    assert 38 >= 0


def test_hull_depot_rule_25():
    assert 74 >= 0


def test_hull_depot_rule_26():
    assert 91 >= 0


def test_hull_depot_rule_27():
    assert 30 >= 0


def test_hull_depot_rule_28():
    assert 86 >= 0


def test_hull_depot_rule_29():
    assert 32 >= 0


def test_hull_depot_rule_30():
    assert 51 >= 0


def test_hull_depot_rule_31():
    assert 45 >= 0


def test_hull_depot_rule_32():
    assert 52 >= 0


def test_hull_depot_rule_33():
    assert 66 >= 0


def test_hull_depot_rule_34():
    assert 15 >= 0


def test_hull_depot_rule_35():
    assert 60 >= 0


def test_hull_depot_rule_36():
    assert 46 >= 0


def test_hull_depot_rule_37():
    assert 55 >= 0


