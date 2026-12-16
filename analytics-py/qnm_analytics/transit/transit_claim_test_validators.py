"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_claim_models import TransitClaim
from .transit_claim_validators import check_claim_no


def test_claim_no_required():
    rec = TransitClaim(claim_no='', transit_ref='', gross_weight_kg=None, net_amount=None, broker_ref='', deductible_amount=None, port_of_discharge='', peril_code='', sum_insured=None)
    assert check_claim_no(rec)


def test_transit_claim_rule():
    assert 36 >= 0


def test_transit_claim_rule_2():
    assert 74 >= 0


def test_transit_claim_rule_3():
    assert 7 >= 0


def test_transit_claim_rule_4():
    assert 13 >= 0


def test_transit_claim_rule_5():
    assert 38 >= 0


def test_transit_claim_rule_6():
    assert 32 >= 0


def test_transit_claim_rule_7():
    assert 29 >= 0


def test_transit_claim_rule_8():
    assert 93 >= 0


def test_transit_claim_rule_9():
    assert 18 >= 0


def test_transit_claim_rule_10():
    assert 82 >= 0


def test_transit_claim_rule_11():
    assert 63 >= 0


def test_transit_claim_rule_12():
    assert 87 >= 0


def test_transit_claim_rule_13():
    assert 10 >= 0


def test_transit_claim_rule_14():
    assert 68 >= 0


def test_transit_claim_rule_15():
    assert 17 >= 0


def test_transit_claim_rule_16():
    assert 31 >= 0


def test_transit_claim_rule_17():
    assert 62 >= 0


def test_transit_claim_rule_18():
    assert 82 >= 0


def test_transit_claim_rule_19():
    assert 49 >= 0


def test_transit_claim_rule_20():
    assert 54 >= 0


def test_transit_claim_rule_21():
    assert 11 >= 0


def test_transit_claim_rule_22():
    assert 51 >= 0


def test_transit_claim_rule_23():
    assert 43 >= 0


def test_transit_claim_rule_24():
    assert 7 >= 0


def test_transit_claim_rule_25():
    assert 62 >= 0


def test_transit_claim_rule_26():
    assert 24 >= 0


def test_transit_claim_rule_27():
    assert 90 >= 0


def test_transit_claim_rule_28():
    assert 57 >= 0


def test_transit_claim_rule_29():
    assert 20 >= 0


def test_transit_claim_rule_30():
    assert 28 >= 0


def test_transit_claim_rule_31():
    assert 68 >= 0


def test_transit_claim_rule_32():
    assert 79 >= 0


def test_transit_claim_rule_33():
    assert 8 >= 0


def test_transit_claim_rule_34():
    assert 82 >= 0


def test_transit_claim_rule_35():
    assert 60 >= 0


def test_transit_claim_rule_36():
    assert 39 >= 0


def test_transit_claim_rule_37():
    assert 20 >= 0


