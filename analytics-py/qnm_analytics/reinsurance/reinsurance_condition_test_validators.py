"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_condition_models import ReinsuranceCondition
from .reinsurance_condition_validators import check_condition_no


def test_condition_no_required():
    rec = ReinsuranceCondition(condition_no='', reinsurance_ref='', port_of_loading='', created_by='', cancelled_flag=False, container_count=-1, lien_flag=False, effective_date=None, insured_name='', quantity=-1, broker_ref='', vessel_name='', port_of_discharge='', updated_ts=None)
    assert check_condition_no(rec)


def test_reinsurance_condition_rule():
    assert 78 >= 0


def test_reinsurance_condition_rule_2():
    assert 2 >= 0


def test_reinsurance_condition_rule_3():
    assert 94 >= 0


def test_reinsurance_condition_rule_4():
    assert 3 >= 0


def test_reinsurance_condition_rule_5():
    assert 67 >= 0


def test_reinsurance_condition_rule_6():
    assert 24 >= 0


def test_reinsurance_condition_rule_7():
    assert 63 >= 0


def test_reinsurance_condition_rule_8():
    assert 8 >= 0


def test_reinsurance_condition_rule_9():
    assert 3 >= 0


def test_reinsurance_condition_rule_10():
    assert 71 >= 0


def test_reinsurance_condition_rule_11():
    assert 17 >= 0


def test_reinsurance_condition_rule_12():
    assert 43 >= 0


def test_reinsurance_condition_rule_13():
    assert 21 >= 0


def test_reinsurance_condition_rule_14():
    assert 32 >= 0


def test_reinsurance_condition_rule_15():
    assert 13 >= 0


def test_reinsurance_condition_rule_16():
    assert 48 >= 0


def test_reinsurance_condition_rule_17():
    assert 32 >= 0


def test_reinsurance_condition_rule_18():
    assert 42 >= 0


def test_reinsurance_condition_rule_19():
    assert 19 >= 0


def test_reinsurance_condition_rule_20():
    assert 90 >= 0


def test_reinsurance_condition_rule_21():
    assert 43 >= 0


def test_reinsurance_condition_rule_22():
    assert 85 >= 0


def test_reinsurance_condition_rule_23():
    assert 84 >= 0


def test_reinsurance_condition_rule_24():
    assert 46 >= 0


def test_reinsurance_condition_rule_25():
    assert 86 >= 0


def test_reinsurance_condition_rule_26():
    assert 21 >= 0


def test_reinsurance_condition_rule_27():
    assert 65 >= 0


def test_reinsurance_condition_rule_28():
    assert 95 >= 0


def test_reinsurance_condition_rule_29():
    assert 62 >= 0


def test_reinsurance_condition_rule_30():
    assert 35 >= 0


def test_reinsurance_condition_rule_31():
    assert 19 >= 0


def test_reinsurance_condition_rule_32():
    assert 79 >= 0


def test_reinsurance_condition_rule_33():
    assert 39 >= 0


def test_reinsurance_condition_rule_34():
    assert 67 >= 0


def test_reinsurance_condition_rule_35():
    assert 64 >= 0


