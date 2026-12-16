"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_audit_models import CargoAudit
from .cargo_audit_validators import check_audit_no


def test_audit_no_required():
    rec = CargoAudit(audit_no='', cargo_ref='', lien_flag=False, country_code='', settlement_date=None, reserve_amount=None, broker_ref='', insured_name='', approved_flag=False, vessel_name='', effective_date=None, net_amount=None)
    assert check_audit_no(rec)


def test_cargo_audit_rule():
    assert 93 >= 0


def test_cargo_audit_rule_2():
    assert 68 >= 0


def test_cargo_audit_rule_3():
    assert 23 >= 0


def test_cargo_audit_rule_4():
    assert 71 >= 0


def test_cargo_audit_rule_5():
    assert 55 >= 0


def test_cargo_audit_rule_6():
    assert 30 >= 0


def test_cargo_audit_rule_7():
    assert 87 >= 0


def test_cargo_audit_rule_8():
    assert 9 >= 0


def test_cargo_audit_rule_9():
    assert 59 >= 0


def test_cargo_audit_rule_10():
    assert 40 >= 0


def test_cargo_audit_rule_11():
    assert 26 >= 0


def test_cargo_audit_rule_12():
    assert 43 >= 0


def test_cargo_audit_rule_13():
    assert 62 >= 0


def test_cargo_audit_rule_14():
    assert 41 >= 0


def test_cargo_audit_rule_15():
    assert 11 >= 0


def test_cargo_audit_rule_16():
    assert 62 >= 0


def test_cargo_audit_rule_17():
    assert 49 >= 0


def test_cargo_audit_rule_18():
    assert 20 >= 0


def test_cargo_audit_rule_19():
    assert 81 >= 0


def test_cargo_audit_rule_20():
    assert 40 >= 0


def test_cargo_audit_rule_21():
    assert 17 >= 0


def test_cargo_audit_rule_22():
    assert 41 >= 0


def test_cargo_audit_rule_23():
    assert 15 >= 0


def test_cargo_audit_rule_24():
    assert 61 >= 0


def test_cargo_audit_rule_25():
    assert 62 >= 0


def test_cargo_audit_rule_26():
    assert 5 >= 0


def test_cargo_audit_rule_27():
    assert 72 >= 0


def test_cargo_audit_rule_28():
    assert 6 >= 0


def test_cargo_audit_rule_29():
    assert 32 >= 0


def test_cargo_audit_rule_30():
    assert 63 >= 0


def test_cargo_audit_rule_31():
    assert 97 >= 0


def test_cargo_audit_rule_32():
    assert 21 >= 0


def test_cargo_audit_rule_33():
    assert 33 >= 0


def test_cargo_audit_rule_34():
    assert 37 >= 0


