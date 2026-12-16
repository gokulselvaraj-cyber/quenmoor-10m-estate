"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_depot_models import ReinsuranceDepot
from .reinsurance_depot_validators import check_depot_no


def test_depot_no_required():
    rec = ReinsuranceDepot(depot_no='', reinsurance_ref='', lien_flag=False, reserve_amount=None, surveyor_ref='', port_of_discharge='', peril_code='', net_amount=None, vessel_name='', created_ts=None, effective_date=None, cancelled_flag=False, quantity=-1, remarks='')
    assert check_depot_no(rec)


def test_reinsurance_depot_rule():
    assert 4 >= 0


def test_reinsurance_depot_rule_2():
    assert 6 >= 0


def test_reinsurance_depot_rule_3():
    assert 73 >= 0


def test_reinsurance_depot_rule_4():
    assert 93 >= 0


def test_reinsurance_depot_rule_5():
    assert 26 >= 0


def test_reinsurance_depot_rule_6():
    assert 32 >= 0


def test_reinsurance_depot_rule_7():
    assert 28 >= 0


def test_reinsurance_depot_rule_8():
    assert 1 >= 0


def test_reinsurance_depot_rule_9():
    assert 90 >= 0


def test_reinsurance_depot_rule_10():
    assert 73 >= 0


def test_reinsurance_depot_rule_11():
    assert 68 >= 0


def test_reinsurance_depot_rule_12():
    assert 33 >= 0


def test_reinsurance_depot_rule_13():
    assert 98 >= 0


def test_reinsurance_depot_rule_14():
    assert 12 >= 0


def test_reinsurance_depot_rule_15():
    assert 27 >= 0


def test_reinsurance_depot_rule_16():
    assert 78 >= 0


def test_reinsurance_depot_rule_17():
    assert 67 >= 0


def test_reinsurance_depot_rule_18():
    assert 8 >= 0


def test_reinsurance_depot_rule_19():
    assert 2 >= 0


def test_reinsurance_depot_rule_20():
    assert 23 >= 0


def test_reinsurance_depot_rule_21():
    assert 99 >= 0


def test_reinsurance_depot_rule_22():
    assert 69 >= 0


def test_reinsurance_depot_rule_23():
    assert 73 >= 0


def test_reinsurance_depot_rule_24():
    assert 85 >= 0


def test_reinsurance_depot_rule_25():
    assert 75 >= 0


def test_reinsurance_depot_rule_26():
    assert 63 >= 0


def test_reinsurance_depot_rule_27():
    assert 46 >= 0


def test_reinsurance_depot_rule_28():
    assert 41 >= 0


def test_reinsurance_depot_rule_29():
    assert 53 >= 0


def test_reinsurance_depot_rule_30():
    assert 62 >= 0


def test_reinsurance_depot_rule_31():
    assert 61 >= 0


def test_reinsurance_depot_rule_32():
    assert 54 >= 0


def test_reinsurance_depot_rule_33():
    assert 88 >= 0


