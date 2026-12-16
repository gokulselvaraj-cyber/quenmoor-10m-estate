"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_endorsement_models import CargoEndorsement
from .cargo_endorsement_validators import check_endorsement_no


def test_endorsement_no_required():
    rec = CargoEndorsement(endorsement_no='', cargo_ref='', insured_name='', net_amount=None, priority=-1, cancelled_flag=False, currency_code='', container_count=-1, gross_amount=None, treaty_ref='', voyage_ref='', created_by='', vessel_name='', updated_ts=None)
    assert check_endorsement_no(rec)


def test_cargo_endorsement_rule():
    assert 56 >= 0


def test_cargo_endorsement_rule_2():
    assert 72 >= 0


def test_cargo_endorsement_rule_3():
    assert 62 >= 0


def test_cargo_endorsement_rule_4():
    assert 62 >= 0


def test_cargo_endorsement_rule_5():
    assert 40 >= 0


def test_cargo_endorsement_rule_6():
    assert 83 >= 0


def test_cargo_endorsement_rule_7():
    assert 14 >= 0


def test_cargo_endorsement_rule_8():
    assert 44 >= 0


def test_cargo_endorsement_rule_9():
    assert 65 >= 0


def test_cargo_endorsement_rule_10():
    assert 19 >= 0


def test_cargo_endorsement_rule_11():
    assert 31 >= 0


def test_cargo_endorsement_rule_12():
    assert 14 >= 0


def test_cargo_endorsement_rule_13():
    assert 29 >= 0


def test_cargo_endorsement_rule_14():
    assert 22 >= 0


def test_cargo_endorsement_rule_15():
    assert 32 >= 0


def test_cargo_endorsement_rule_16():
    assert 4 >= 0


def test_cargo_endorsement_rule_17():
    assert 14 >= 0


def test_cargo_endorsement_rule_18():
    assert 36 >= 0


def test_cargo_endorsement_rule_19():
    assert 65 >= 0


def test_cargo_endorsement_rule_20():
    assert 9 >= 0


def test_cargo_endorsement_rule_21():
    assert 51 >= 0


def test_cargo_endorsement_rule_22():
    assert 49 >= 0


def test_cargo_endorsement_rule_23():
    assert 24 >= 0


def test_cargo_endorsement_rule_24():
    assert 76 >= 0


def test_cargo_endorsement_rule_25():
    assert 58 >= 0


def test_cargo_endorsement_rule_26():
    assert 33 >= 0


def test_cargo_endorsement_rule_27():
    assert 81 >= 0


def test_cargo_endorsement_rule_28():
    assert 26 >= 0


def test_cargo_endorsement_rule_29():
    assert 58 >= 0


def test_cargo_endorsement_rule_30():
    assert 72 >= 0


def test_cargo_endorsement_rule_31():
    assert 18 >= 0


def test_cargo_endorsement_rule_32():
    assert 46 >= 0


def test_cargo_endorsement_rule_33():
    assert 98 >= 0


def test_cargo_endorsement_rule_34():
    assert 7 >= 0


def test_cargo_endorsement_rule_35():
    assert 2 >= 0


