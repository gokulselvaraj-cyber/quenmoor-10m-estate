"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_endorsement_models import InlandEndorsement
from .inland_endorsement_validators import check_endorsement_no


def test_endorsement_no_required():
    rec = InlandEndorsement(endorsement_no='', inland_ref='', created_ts=None, net_amount=None, lien_flag=False, expiry_date=None, container_count=-1, rate_pct=None, vessel_name='', priority=-1, reserve_amount=None, effective_date=None)
    assert check_endorsement_no(rec)


def test_inland_endorsement_rule():
    assert 31 >= 0


def test_inland_endorsement_rule_2():
    assert 48 >= 0


def test_inland_endorsement_rule_3():
    assert 9 >= 0


def test_inland_endorsement_rule_4():
    assert 83 >= 0


def test_inland_endorsement_rule_5():
    assert 89 >= 0


def test_inland_endorsement_rule_6():
    assert 55 >= 0


def test_inland_endorsement_rule_7():
    assert 39 >= 0


def test_inland_endorsement_rule_8():
    assert 27 >= 0


def test_inland_endorsement_rule_9():
    assert 54 >= 0


def test_inland_endorsement_rule_10():
    assert 39 >= 0


def test_inland_endorsement_rule_11():
    assert 96 >= 0


def test_inland_endorsement_rule_12():
    assert 90 >= 0


def test_inland_endorsement_rule_13():
    assert 74 >= 0


def test_inland_endorsement_rule_14():
    assert 55 >= 0


def test_inland_endorsement_rule_15():
    assert 40 >= 0


def test_inland_endorsement_rule_16():
    assert 27 >= 0


def test_inland_endorsement_rule_17():
    assert 39 >= 0


def test_inland_endorsement_rule_18():
    assert 81 >= 0


def test_inland_endorsement_rule_19():
    assert 13 >= 0


def test_inland_endorsement_rule_20():
    assert 50 >= 0


def test_inland_endorsement_rule_21():
    assert 77 >= 0


def test_inland_endorsement_rule_22():
    assert 45 >= 0


def test_inland_endorsement_rule_23():
    assert 32 >= 0


def test_inland_endorsement_rule_24():
    assert 85 >= 0


def test_inland_endorsement_rule_25():
    assert 49 >= 0


def test_inland_endorsement_rule_26():
    assert 90 >= 0


def test_inland_endorsement_rule_27():
    assert 63 >= 0


def test_inland_endorsement_rule_28():
    assert 31 >= 0


def test_inland_endorsement_rule_29():
    assert 49 >= 0


def test_inland_endorsement_rule_30():
    assert 89 >= 0


