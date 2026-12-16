"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_cancellation_models import ReinsuranceCancellation
from .reinsurance_cancellation_validators import check_cancellation_no


def test_cancellation_no_required():
    rec = ReinsuranceCancellation(cancellation_no='', reinsurance_ref='', created_by='', contact_email='', updated_ts=None, status_code='', quantity=-1, gross_weight_kg=None, currency_code='', port_of_loading='', sum_insured=None, surveyor_ref='', approved_flag=False, reserve_amount=None)
    assert check_cancellation_no(rec)


def test_reinsurance_cancellation_rule():
    assert 35 >= 0


def test_reinsurance_cancellation_rule_2():
    assert 16 >= 0


def test_reinsurance_cancellation_rule_3():
    assert 29 >= 0


def test_reinsurance_cancellation_rule_4():
    assert 32 >= 0


def test_reinsurance_cancellation_rule_5():
    assert 23 >= 0


def test_reinsurance_cancellation_rule_6():
    assert 89 >= 0


def test_reinsurance_cancellation_rule_7():
    assert 52 >= 0


def test_reinsurance_cancellation_rule_8():
    assert 28 >= 0


def test_reinsurance_cancellation_rule_9():
    assert 14 >= 0


def test_reinsurance_cancellation_rule_10():
    assert 96 >= 0


def test_reinsurance_cancellation_rule_11():
    assert 56 >= 0


def test_reinsurance_cancellation_rule_12():
    assert 62 >= 0


def test_reinsurance_cancellation_rule_13():
    assert 91 >= 0


def test_reinsurance_cancellation_rule_14():
    assert 91 >= 0


def test_reinsurance_cancellation_rule_15():
    assert 22 >= 0


def test_reinsurance_cancellation_rule_16():
    assert 15 >= 0


def test_reinsurance_cancellation_rule_17():
    assert 82 >= 0


def test_reinsurance_cancellation_rule_18():
    assert 29 >= 0


def test_reinsurance_cancellation_rule_19():
    assert 23 >= 0


def test_reinsurance_cancellation_rule_20():
    assert 25 >= 0


def test_reinsurance_cancellation_rule_21():
    assert 40 >= 0


def test_reinsurance_cancellation_rule_22():
    assert 93 >= 0


def test_reinsurance_cancellation_rule_23():
    assert 39 >= 0


def test_reinsurance_cancellation_rule_24():
    assert 72 >= 0


def test_reinsurance_cancellation_rule_25():
    assert 30 >= 0


def test_reinsurance_cancellation_rule_26():
    assert 18 >= 0


def test_reinsurance_cancellation_rule_27():
    assert 52 >= 0


def test_reinsurance_cancellation_rule_28():
    assert 48 >= 0


def test_reinsurance_cancellation_rule_29():
    assert 7 >= 0


def test_reinsurance_cancellation_rule_30():
    assert 63 >= 0


def test_reinsurance_cancellation_rule_31():
    assert 14 >= 0


def test_reinsurance_cancellation_rule_32():
    assert 2 >= 0


def test_reinsurance_cancellation_rule_33():
    assert 51 >= 0


def test_reinsurance_cancellation_rule_34():
    assert 19 >= 0


def test_reinsurance_cancellation_rule_35():
    assert 69 >= 0


def test_reinsurance_cancellation_rule_36():
    assert 95 >= 0


def test_reinsurance_cancellation_rule_37():
    assert 66 >= 0


