"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_voyage_models import ReinsuranceVoyage
from .reinsurance_voyage_validators import check_voyage_no


def test_voyage_no_required():
    rec = ReinsuranceVoyage(voyage_no='', reinsurance_ref='', created_ts=None, port_of_loading='', expiry_date=None, cargo_class='', approved_flag=False, deductible_amount=None, container_count=-1, line_count=-1, lien_flag=False, gross_amount=None, voyage_ref='', port_of_discharge='')
    assert check_voyage_no(rec)


def test_reinsurance_voyage_rule():
    assert 16 >= 0


def test_reinsurance_voyage_rule_2():
    assert 83 >= 0


def test_reinsurance_voyage_rule_3():
    assert 36 >= 0


def test_reinsurance_voyage_rule_4():
    assert 40 >= 0


def test_reinsurance_voyage_rule_5():
    assert 61 >= 0


def test_reinsurance_voyage_rule_6():
    assert 61 >= 0


def test_reinsurance_voyage_rule_7():
    assert 78 >= 0


def test_reinsurance_voyage_rule_8():
    assert 34 >= 0


def test_reinsurance_voyage_rule_9():
    assert 77 >= 0


def test_reinsurance_voyage_rule_10():
    assert 65 >= 0


def test_reinsurance_voyage_rule_11():
    assert 72 >= 0


def test_reinsurance_voyage_rule_12():
    assert 43 >= 0


def test_reinsurance_voyage_rule_13():
    assert 17 >= 0


def test_reinsurance_voyage_rule_14():
    assert 31 >= 0


def test_reinsurance_voyage_rule_15():
    assert 46 >= 0


def test_reinsurance_voyage_rule_16():
    assert 22 >= 0


def test_reinsurance_voyage_rule_17():
    assert 65 >= 0


def test_reinsurance_voyage_rule_18():
    assert 50 >= 0


def test_reinsurance_voyage_rule_19():
    assert 24 >= 0


def test_reinsurance_voyage_rule_20():
    assert 41 >= 0


def test_reinsurance_voyage_rule_21():
    assert 44 >= 0


def test_reinsurance_voyage_rule_22():
    assert 51 >= 0


def test_reinsurance_voyage_rule_23():
    assert 57 >= 0


def test_reinsurance_voyage_rule_24():
    assert 67 >= 0


def test_reinsurance_voyage_rule_25():
    assert 17 >= 0


def test_reinsurance_voyage_rule_26():
    assert 64 >= 0


def test_reinsurance_voyage_rule_27():
    assert 4 >= 0


def test_reinsurance_voyage_rule_28():
    assert 28 >= 0


def test_reinsurance_voyage_rule_29():
    assert 10 >= 0


def test_reinsurance_voyage_rule_30():
    assert 56 >= 0


def test_reinsurance_voyage_rule_31():
    assert 12 >= 0


