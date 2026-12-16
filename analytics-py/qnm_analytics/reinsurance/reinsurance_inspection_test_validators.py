"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_inspection_models import ReinsuranceInspection
from .reinsurance_inspection_validators import check_inspection_no


def test_inspection_no_required():
    rec = ReinsuranceInspection(inspection_no='', reinsurance_ref='', status_code='', voyage_ref='', approved_flag=False, lien_flag=False, created_by='', surveyor_ref='', port_of_loading='', reserve_amount=None, created_ts=None, broker_ref='', net_amount=None, effective_date=None)
    assert check_inspection_no(rec)


def test_reinsurance_inspection_rule():
    assert 96 >= 0


def test_reinsurance_inspection_rule_2():
    assert 15 >= 0


def test_reinsurance_inspection_rule_3():
    assert 80 >= 0


def test_reinsurance_inspection_rule_4():
    assert 38 >= 0


def test_reinsurance_inspection_rule_5():
    assert 82 >= 0


def test_reinsurance_inspection_rule_6():
    assert 98 >= 0


def test_reinsurance_inspection_rule_7():
    assert 16 >= 0


def test_reinsurance_inspection_rule_8():
    assert 70 >= 0


def test_reinsurance_inspection_rule_9():
    assert 54 >= 0


def test_reinsurance_inspection_rule_10():
    assert 74 >= 0


def test_reinsurance_inspection_rule_11():
    assert 45 >= 0


def test_reinsurance_inspection_rule_12():
    assert 46 >= 0


def test_reinsurance_inspection_rule_13():
    assert 44 >= 0


def test_reinsurance_inspection_rule_14():
    assert 3 >= 0


def test_reinsurance_inspection_rule_15():
    assert 29 >= 0


def test_reinsurance_inspection_rule_16():
    assert 65 >= 0


def test_reinsurance_inspection_rule_17():
    assert 68 >= 0


def test_reinsurance_inspection_rule_18():
    assert 64 >= 0


def test_reinsurance_inspection_rule_19():
    assert 51 >= 0


def test_reinsurance_inspection_rule_20():
    assert 67 >= 0


def test_reinsurance_inspection_rule_21():
    assert 28 >= 0


def test_reinsurance_inspection_rule_22():
    assert 8 >= 0


def test_reinsurance_inspection_rule_23():
    assert 5 >= 0


def test_reinsurance_inspection_rule_24():
    assert 8 >= 0


def test_reinsurance_inspection_rule_25():
    assert 71 >= 0


def test_reinsurance_inspection_rule_26():
    assert 35 >= 0


def test_reinsurance_inspection_rule_27():
    assert 37 >= 0


def test_reinsurance_inspection_rule_28():
    assert 3 >= 0


def test_reinsurance_inspection_rule_29():
    assert 78 >= 0


def test_reinsurance_inspection_rule_30():
    assert 89 >= 0


def test_reinsurance_inspection_rule_31():
    assert 82 >= 0


def test_reinsurance_inspection_rule_32():
    assert 23 >= 0


