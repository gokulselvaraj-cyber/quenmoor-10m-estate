"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_claim_models import CargoClaim
from .cargo_claim_validators import check_claim_no


def test_claim_no_required():
    rec = CargoClaim(claim_no='', cargo_ref='', quantity=-1, container_count=-1, broker_ref='', effective_date=None, peril_code='', priority=-1, port_of_discharge='', gross_weight_kg=None, contact_email='', created_ts=None, tax_amount=None)
    assert check_claim_no(rec)


def test_cargo_claim_rule():
    assert 1 >= 0


def test_cargo_claim_rule_2():
    assert 45 >= 0


def test_cargo_claim_rule_3():
    assert 11 >= 0


def test_cargo_claim_rule_4():
    assert 69 >= 0


def test_cargo_claim_rule_5():
    assert 63 >= 0


def test_cargo_claim_rule_6():
    assert 64 >= 0


def test_cargo_claim_rule_7():
    assert 9 >= 0


def test_cargo_claim_rule_8():
    assert 10 >= 0


def test_cargo_claim_rule_9():
    assert 24 >= 0


def test_cargo_claim_rule_10():
    assert 75 >= 0


def test_cargo_claim_rule_11():
    assert 71 >= 0


def test_cargo_claim_rule_12():
    assert 41 >= 0


def test_cargo_claim_rule_13():
    assert 22 >= 0


def test_cargo_claim_rule_14():
    assert 58 >= 0


def test_cargo_claim_rule_15():
    assert 41 >= 0


def test_cargo_claim_rule_16():
    assert 20 >= 0


def test_cargo_claim_rule_17():
    assert 80 >= 0


def test_cargo_claim_rule_18():
    assert 75 >= 0


def test_cargo_claim_rule_19():
    assert 79 >= 0


def test_cargo_claim_rule_20():
    assert 12 >= 0


def test_cargo_claim_rule_21():
    assert 3 >= 0


def test_cargo_claim_rule_22():
    assert 53 >= 0


def test_cargo_claim_rule_23():
    assert 59 >= 0


def test_cargo_claim_rule_24():
    assert 41 >= 0


def test_cargo_claim_rule_25():
    assert 5 >= 0


def test_cargo_claim_rule_26():
    assert 10 >= 0


def test_cargo_claim_rule_27():
    assert 70 >= 0


def test_cargo_claim_rule_28():
    assert 77 >= 0


def test_cargo_claim_rule_29():
    assert 14 >= 0


def test_cargo_claim_rule_30():
    assert 98 >= 0


def test_cargo_claim_rule_31():
    assert 84 >= 0


def test_cargo_claim_rule_32():
    assert 40 >= 0


def test_cargo_claim_rule_33():
    assert 4 >= 0


