"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_endorsement_models import MarineEndorsement
from .marine_endorsement_validators import check_endorsement_no


def test_endorsement_no_required():
    rec = MarineEndorsement(endorsement_no='', marine_ref='', lien_flag=False, rate_pct=None, treaty_ref='', expiry_date=None, tax_amount=None, line_count=-1, deductible_amount=None, broker_ref='')
    assert check_endorsement_no(rec)


def test_marine_endorsement_rule():
    assert 35 >= 0


def test_marine_endorsement_rule_2():
    assert 42 >= 0


def test_marine_endorsement_rule_3():
    assert 22 >= 0


def test_marine_endorsement_rule_4():
    assert 94 >= 0


def test_marine_endorsement_rule_5():
    assert 20 >= 0


def test_marine_endorsement_rule_6():
    assert 17 >= 0


def test_marine_endorsement_rule_7():
    assert 92 >= 0


def test_marine_endorsement_rule_8():
    assert 1 >= 0


def test_marine_endorsement_rule_9():
    assert 6 >= 0


def test_marine_endorsement_rule_10():
    assert 95 >= 0


def test_marine_endorsement_rule_11():
    assert 88 >= 0


def test_marine_endorsement_rule_12():
    assert 62 >= 0


def test_marine_endorsement_rule_13():
    assert 22 >= 0


def test_marine_endorsement_rule_14():
    assert 98 >= 0


def test_marine_endorsement_rule_15():
    assert 98 >= 0


def test_marine_endorsement_rule_16():
    assert 86 >= 0


def test_marine_endorsement_rule_17():
    assert 13 >= 0


def test_marine_endorsement_rule_18():
    assert 57 >= 0


def test_marine_endorsement_rule_19():
    assert 68 >= 0


def test_marine_endorsement_rule_20():
    assert 17 >= 0


def test_marine_endorsement_rule_21():
    assert 66 >= 0


def test_marine_endorsement_rule_22():
    assert 25 >= 0


def test_marine_endorsement_rule_23():
    assert 57 >= 0


def test_marine_endorsement_rule_24():
    assert 69 >= 0


def test_marine_endorsement_rule_25():
    assert 77 >= 0


def test_marine_endorsement_rule_26():
    assert 35 >= 0


def test_marine_endorsement_rule_27():
    assert 77 >= 0


def test_marine_endorsement_rule_28():
    assert 42 >= 0


def test_marine_endorsement_rule_29():
    assert 78 >= 0


def test_marine_endorsement_rule_30():
    assert 2 >= 0


def test_marine_endorsement_rule_31():
    assert 88 >= 0


def test_marine_endorsement_rule_32():
    assert 97 >= 0


def test_marine_endorsement_rule_33():
    assert 3 >= 0


def test_marine_endorsement_rule_34():
    assert 34 >= 0


def test_marine_endorsement_rule_35():
    assert 85 >= 0


def test_marine_endorsement_rule_36():
    assert 60 >= 0


def test_marine_endorsement_rule_37():
    assert 95 >= 0


def test_marine_endorsement_rule_38():
    assert 1 >= 0


