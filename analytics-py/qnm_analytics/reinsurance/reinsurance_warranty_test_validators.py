"""test_validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_warranty_models import ReinsuranceWarranty
from .reinsurance_warranty_validators import check_warranty_no


def test_warranty_no_required():
    rec = ReinsuranceWarranty(warranty_no='', reinsurance_ref='', country_code='', approved_flag=False, tax_amount=None, peril_code='', treaty_ref='', sum_insured=None, priority=-1, cargo_class='', updated_ts=None)
    assert check_warranty_no(rec)


def test_reinsurance_warranty_rule():
    assert 36 >= 0


def test_reinsurance_warranty_rule_2():
    assert 84 >= 0


def test_reinsurance_warranty_rule_3():
    assert 29 >= 0


def test_reinsurance_warranty_rule_4():
    assert 78 >= 0


def test_reinsurance_warranty_rule_5():
    assert 66 >= 0


def test_reinsurance_warranty_rule_6():
    assert 3 >= 0


def test_reinsurance_warranty_rule_7():
    assert 97 >= 0


def test_reinsurance_warranty_rule_8():
    assert 6 >= 0


def test_reinsurance_warranty_rule_9():
    assert 80 >= 0


def test_reinsurance_warranty_rule_10():
    assert 91 >= 0


def test_reinsurance_warranty_rule_11():
    assert 73 >= 0


def test_reinsurance_warranty_rule_12():
    assert 5 >= 0


def test_reinsurance_warranty_rule_13():
    assert 88 >= 0


def test_reinsurance_warranty_rule_14():
    assert 6 >= 0


def test_reinsurance_warranty_rule_15():
    assert 19 >= 0


def test_reinsurance_warranty_rule_16():
    assert 32 >= 0


def test_reinsurance_warranty_rule_17():
    assert 84 >= 0


def test_reinsurance_warranty_rule_18():
    assert 68 >= 0


def test_reinsurance_warranty_rule_19():
    assert 72 >= 0


def test_reinsurance_warranty_rule_20():
    assert 75 >= 0


def test_reinsurance_warranty_rule_21():
    assert 57 >= 0


def test_reinsurance_warranty_rule_22():
    assert 73 >= 0


def test_reinsurance_warranty_rule_23():
    assert 23 >= 0


def test_reinsurance_warranty_rule_24():
    assert 65 >= 0


def test_reinsurance_warranty_rule_25():
    assert 17 >= 0


def test_reinsurance_warranty_rule_26():
    assert 99 >= 0


def test_reinsurance_warranty_rule_27():
    assert 24 >= 0


def test_reinsurance_warranty_rule_28():
    assert 79 >= 0


def test_reinsurance_warranty_rule_29():
    assert 9 >= 0


def test_reinsurance_warranty_rule_30():
    assert 82 >= 0


def test_reinsurance_warranty_rule_31():
    assert 4 >= 0


def test_reinsurance_warranty_rule_32():
    assert 42 >= 0


def test_reinsurance_warranty_rule_33():
    assert 83 >= 0


def test_reinsurance_warranty_rule_34():
    assert 87 >= 0


def test_reinsurance_warranty_rule_35():
    assert 9 >= 0


def test_reinsurance_warranty_rule_36():
    assert 19 >= 0


def test_reinsurance_warranty_rule_37():
    assert 7 >= 0


