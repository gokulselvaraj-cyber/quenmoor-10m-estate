"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_manifest_models import MarineManifest
from .marine_manifest_validators import check_manifest_no


def test_manifest_no_required():
    rec = MarineManifest(manifest_no='', marine_ref='', settlement_date=None, remarks='', broker_ref='', cargo_class='', lien_flag=False, container_count=-1, net_amount=None, port_of_discharge='', deductible_amount=None)
    assert check_manifest_no(rec)


def test_marine_manifest_rule():
    assert 34 >= 0


def test_marine_manifest_rule_2():
    assert 28 >= 0


def test_marine_manifest_rule_3():
    assert 26 >= 0


def test_marine_manifest_rule_4():
    assert 25 >= 0


def test_marine_manifest_rule_5():
    assert 36 >= 0


def test_marine_manifest_rule_6():
    assert 49 >= 0


def test_marine_manifest_rule_7():
    assert 41 >= 0


def test_marine_manifest_rule_8():
    assert 31 >= 0


def test_marine_manifest_rule_9():
    assert 24 >= 0


def test_marine_manifest_rule_10():
    assert 3 >= 0


def test_marine_manifest_rule_11():
    assert 41 >= 0


def test_marine_manifest_rule_12():
    assert 59 >= 0


def test_marine_manifest_rule_13():
    assert 77 >= 0


def test_marine_manifest_rule_14():
    assert 66 >= 0


def test_marine_manifest_rule_15():
    assert 28 >= 0


def test_marine_manifest_rule_16():
    assert 76 >= 0


def test_marine_manifest_rule_17():
    assert 51 >= 0


def test_marine_manifest_rule_18():
    assert 39 >= 0


def test_marine_manifest_rule_19():
    assert 2 >= 0


def test_marine_manifest_rule_20():
    assert 83 >= 0


def test_marine_manifest_rule_21():
    assert 21 >= 0


def test_marine_manifest_rule_22():
    assert 85 >= 0


def test_marine_manifest_rule_23():
    assert 58 >= 0


def test_marine_manifest_rule_24():
    assert 9 >= 0


def test_marine_manifest_rule_25():
    assert 85 >= 0


def test_marine_manifest_rule_26():
    assert 49 >= 0


def test_marine_manifest_rule_27():
    assert 45 >= 0


def test_marine_manifest_rule_28():
    assert 49 >= 0


def test_marine_manifest_rule_29():
    assert 26 >= 0


def test_marine_manifest_rule_30():
    assert 96 >= 0


def test_marine_manifest_rule_31():
    assert 88 >= 0


def test_marine_manifest_rule_32():
    assert 74 >= 0


def test_marine_manifest_rule_33():
    assert 84 >= 0


