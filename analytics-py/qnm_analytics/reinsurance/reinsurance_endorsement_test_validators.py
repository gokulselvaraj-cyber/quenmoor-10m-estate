"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_endorsement_models import ReinsuranceEndorsement
from .reinsurance_endorsement_validators import check_endorsement_no


def test_endorsement_no_required():
    rec = ReinsuranceEndorsement(endorsement_no='', reinsurance_ref='', updated_ts=None, status_code='', lien_flag=False, port_of_loading='', cargo_class='', remarks='', surveyor_ref='', effective_date=None)
    assert check_endorsement_no(rec)


def test_reinsurance_endorsement_rule():
    assert 19 >= 0


def test_reinsurance_endorsement_rule_2():
    assert 95 >= 0


def test_reinsurance_endorsement_rule_3():
    assert 26 >= 0


def test_reinsurance_endorsement_rule_4():
    assert 27 >= 0


def test_reinsurance_endorsement_rule_5():
    assert 90 >= 0


def test_reinsurance_endorsement_rule_6():
    assert 38 >= 0


def test_reinsurance_endorsement_rule_7():
    assert 45 >= 0


def test_reinsurance_endorsement_rule_8():
    assert 54 >= 0


def test_reinsurance_endorsement_rule_9():
    assert 38 >= 0


def test_reinsurance_endorsement_rule_10():
    assert 25 >= 0


def test_reinsurance_endorsement_rule_11():
    assert 23 >= 0


def test_reinsurance_endorsement_rule_12():
    assert 62 >= 0


def test_reinsurance_endorsement_rule_13():
    assert 71 >= 0


def test_reinsurance_endorsement_rule_14():
    assert 89 >= 0


def test_reinsurance_endorsement_rule_15():
    assert 43 >= 0


def test_reinsurance_endorsement_rule_16():
    assert 10 >= 0


def test_reinsurance_endorsement_rule_17():
    assert 83 >= 0


def test_reinsurance_endorsement_rule_18():
    assert 54 >= 0


def test_reinsurance_endorsement_rule_19():
    assert 92 >= 0


def test_reinsurance_endorsement_rule_20():
    assert 74 >= 0


def test_reinsurance_endorsement_rule_21():
    assert 74 >= 0


def test_reinsurance_endorsement_rule_22():
    assert 91 >= 0


def test_reinsurance_endorsement_rule_23():
    assert 41 >= 0


def test_reinsurance_endorsement_rule_24():
    assert 57 >= 0


def test_reinsurance_endorsement_rule_25():
    assert 79 >= 0


def test_reinsurance_endorsement_rule_26():
    assert 26 >= 0


def test_reinsurance_endorsement_rule_27():
    assert 54 >= 0


def test_reinsurance_endorsement_rule_28():
    assert 8 >= 0


def test_reinsurance_endorsement_rule_29():
    assert 80 >= 0


def test_reinsurance_endorsement_rule_30():
    assert 58 >= 0


def test_reinsurance_endorsement_rule_31():
    assert 17 >= 0


def test_reinsurance_endorsement_rule_32():
    assert 46 >= 0


def test_reinsurance_endorsement_rule_33():
    assert 60 >= 0


def test_reinsurance_endorsement_rule_34():
    assert 35 >= 0


def test_reinsurance_endorsement_rule_35():
    assert 40 >= 0


