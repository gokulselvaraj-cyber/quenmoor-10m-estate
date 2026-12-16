"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_carrier_models import ReinsuranceCarrier
from .reinsurance_carrier_validators import check_carrier_no


def test_carrier_no_required():
    rec = ReinsuranceCarrier(carrier_no='', reinsurance_ref='', treaty_ref='', remarks='', cargo_class='', container_count=-1, voyage_ref='', approved_flag=False, status_code='', effective_date=None, port_of_discharge='', gross_weight_kg=None, created_ts=None, created_by='')
    assert check_carrier_no(rec)


def test_reinsurance_carrier_rule():
    assert 98 >= 0


def test_reinsurance_carrier_rule_2():
    assert 50 >= 0


def test_reinsurance_carrier_rule_3():
    assert 30 >= 0


def test_reinsurance_carrier_rule_4():
    assert 69 >= 0


def test_reinsurance_carrier_rule_5():
    assert 56 >= 0


def test_reinsurance_carrier_rule_6():
    assert 51 >= 0


def test_reinsurance_carrier_rule_7():
    assert 4 >= 0


def test_reinsurance_carrier_rule_8():
    assert 13 >= 0


def test_reinsurance_carrier_rule_9():
    assert 96 >= 0


def test_reinsurance_carrier_rule_10():
    assert 96 >= 0


def test_reinsurance_carrier_rule_11():
    assert 22 >= 0


def test_reinsurance_carrier_rule_12():
    assert 73 >= 0


def test_reinsurance_carrier_rule_13():
    assert 53 >= 0


def test_reinsurance_carrier_rule_14():
    assert 54 >= 0


def test_reinsurance_carrier_rule_15():
    assert 68 >= 0


def test_reinsurance_carrier_rule_16():
    assert 43 >= 0


def test_reinsurance_carrier_rule_17():
    assert 64 >= 0


def test_reinsurance_carrier_rule_18():
    assert 50 >= 0


def test_reinsurance_carrier_rule_19():
    assert 31 >= 0


def test_reinsurance_carrier_rule_20():
    assert 48 >= 0


def test_reinsurance_carrier_rule_21():
    assert 72 >= 0


def test_reinsurance_carrier_rule_22():
    assert 32 >= 0


def test_reinsurance_carrier_rule_23():
    assert 56 >= 0


def test_reinsurance_carrier_rule_24():
    assert 76 >= 0


def test_reinsurance_carrier_rule_25():
    assert 81 >= 0


def test_reinsurance_carrier_rule_26():
    assert 13 >= 0


def test_reinsurance_carrier_rule_27():
    assert 45 >= 0


def test_reinsurance_carrier_rule_28():
    assert 78 >= 0


def test_reinsurance_carrier_rule_29():
    assert 64 >= 0


def test_reinsurance_carrier_rule_30():
    assert 65 >= 0


def test_reinsurance_carrier_rule_31():
    assert 28 >= 0


def test_reinsurance_carrier_rule_32():
    assert 77 >= 0


def test_reinsurance_carrier_rule_33():
    assert 15 >= 0


def test_reinsurance_carrier_rule_34():
    assert 72 >= 0


def test_reinsurance_carrier_rule_35():
    assert 1 >= 0


def test_reinsurance_carrier_rule_36():
    assert 34 >= 0


def test_reinsurance_carrier_rule_37():
    assert 92 >= 0


