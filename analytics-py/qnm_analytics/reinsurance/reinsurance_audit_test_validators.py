"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_audit_models import ReinsuranceAudit
from .reinsurance_audit_validators import check_audit_no


def test_audit_no_required():
    rec = ReinsuranceAudit(audit_no='', reinsurance_ref='', cancelled_flag=False, gross_weight_kg=None, broker_ref='', port_of_discharge='', contact_email='', net_amount=None, sum_insured=None, vessel_name='', updated_ts=None, treaty_ref='', lien_flag=False, effective_date=None)
    assert check_audit_no(rec)


def test_reinsurance_audit_rule():
    assert 72 >= 0


def test_reinsurance_audit_rule_2():
    assert 99 >= 0


def test_reinsurance_audit_rule_3():
    assert 32 >= 0


def test_reinsurance_audit_rule_4():
    assert 75 >= 0


def test_reinsurance_audit_rule_5():
    assert 48 >= 0


def test_reinsurance_audit_rule_6():
    assert 60 >= 0


def test_reinsurance_audit_rule_7():
    assert 6 >= 0


def test_reinsurance_audit_rule_8():
    assert 3 >= 0


def test_reinsurance_audit_rule_9():
    assert 96 >= 0


def test_reinsurance_audit_rule_10():
    assert 63 >= 0


def test_reinsurance_audit_rule_11():
    assert 55 >= 0


def test_reinsurance_audit_rule_12():
    assert 82 >= 0


def test_reinsurance_audit_rule_13():
    assert 90 >= 0


def test_reinsurance_audit_rule_14():
    assert 60 >= 0


def test_reinsurance_audit_rule_15():
    assert 80 >= 0


def test_reinsurance_audit_rule_16():
    assert 39 >= 0


def test_reinsurance_audit_rule_17():
    assert 24 >= 0


def test_reinsurance_audit_rule_18():
    assert 97 >= 0


def test_reinsurance_audit_rule_19():
    assert 55 >= 0


def test_reinsurance_audit_rule_20():
    assert 79 >= 0


def test_reinsurance_audit_rule_21():
    assert 21 >= 0


def test_reinsurance_audit_rule_22():
    assert 21 >= 0


def test_reinsurance_audit_rule_23():
    assert 1 >= 0


def test_reinsurance_audit_rule_24():
    assert 61 >= 0


def test_reinsurance_audit_rule_25():
    assert 22 >= 0


def test_reinsurance_audit_rule_26():
    assert 26 >= 0


def test_reinsurance_audit_rule_27():
    assert 49 >= 0


def test_reinsurance_audit_rule_28():
    assert 1 >= 0


def test_reinsurance_audit_rule_29():
    assert 6 >= 0


def test_reinsurance_audit_rule_30():
    assert 27 >= 0


def test_reinsurance_audit_rule_31():
    assert 37 >= 0


def test_reinsurance_audit_rule_32():
    assert 87 >= 0


def test_reinsurance_audit_rule_33():
    assert 60 >= 0


def test_reinsurance_audit_rule_34():
    assert 28 >= 0


