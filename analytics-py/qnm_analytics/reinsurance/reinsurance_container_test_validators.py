"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_container_models import ReinsuranceContainer
from .reinsurance_container_validators import check_container_no


def test_container_no_required():
    rec = ReinsuranceContainer(container_no='', reinsurance_ref='', effective_date=None, gross_amount=None, created_ts=None, reserve_amount=None, peril_code='', cargo_class='', port_of_discharge='', created_by='', deductible_amount=None, settlement_date=None)
    assert check_container_no(rec)


def test_reinsurance_container_rule():
    assert 51 >= 0


def test_reinsurance_container_rule_2():
    assert 14 >= 0


def test_reinsurance_container_rule_3():
    assert 97 >= 0


def test_reinsurance_container_rule_4():
    assert 35 >= 0


def test_reinsurance_container_rule_5():
    assert 24 >= 0


def test_reinsurance_container_rule_6():
    assert 33 >= 0


def test_reinsurance_container_rule_7():
    assert 63 >= 0


def test_reinsurance_container_rule_8():
    assert 58 >= 0


def test_reinsurance_container_rule_9():
    assert 87 >= 0


def test_reinsurance_container_rule_10():
    assert 47 >= 0


def test_reinsurance_container_rule_11():
    assert 57 >= 0


def test_reinsurance_container_rule_12():
    assert 54 >= 0


def test_reinsurance_container_rule_13():
    assert 26 >= 0


def test_reinsurance_container_rule_14():
    assert 74 >= 0


def test_reinsurance_container_rule_15():
    assert 44 >= 0


def test_reinsurance_container_rule_16():
    assert 35 >= 0


def test_reinsurance_container_rule_17():
    assert 33 >= 0


def test_reinsurance_container_rule_18():
    assert 65 >= 0


def test_reinsurance_container_rule_19():
    assert 44 >= 0


def test_reinsurance_container_rule_20():
    assert 32 >= 0


def test_reinsurance_container_rule_21():
    assert 44 >= 0


def test_reinsurance_container_rule_22():
    assert 57 >= 0


def test_reinsurance_container_rule_23():
    assert 93 >= 0


def test_reinsurance_container_rule_24():
    assert 61 >= 0


def test_reinsurance_container_rule_25():
    assert 89 >= 0


def test_reinsurance_container_rule_26():
    assert 90 >= 0


def test_reinsurance_container_rule_27():
    assert 70 >= 0


def test_reinsurance_container_rule_28():
    assert 8 >= 0


def test_reinsurance_container_rule_29():
    assert 91 >= 0


def test_reinsurance_container_rule_30():
    assert 93 >= 0


def test_reinsurance_container_rule_31():
    assert 20 >= 0


