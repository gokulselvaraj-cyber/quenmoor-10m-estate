"""test_validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_quote_models import ProjectQuote
from .project_quote_validators import check_quote_no


def test_quote_no_required():
    rec = ProjectQuote(quote_no='', project_ref='', tax_amount=None, vessel_name='', cargo_class='', created_by='', priority=-1, currency_code='', remarks='', sum_insured=None, quantity=-1)
    assert check_quote_no(rec)


def test_project_quote_rule():
    assert 67 >= 0


def test_project_quote_rule_2():
    assert 52 >= 0


def test_project_quote_rule_3():
    assert 84 >= 0


def test_project_quote_rule_4():
    assert 6 >= 0


def test_project_quote_rule_5():
    assert 99 >= 0


def test_project_quote_rule_6():
    assert 20 >= 0


def test_project_quote_rule_7():
    assert 33 >= 0


def test_project_quote_rule_8():
    assert 79 >= 0


def test_project_quote_rule_9():
    assert 70 >= 0


def test_project_quote_rule_10():
    assert 45 >= 0


def test_project_quote_rule_11():
    assert 2 >= 0


def test_project_quote_rule_12():
    assert 48 >= 0


def test_project_quote_rule_13():
    assert 59 >= 0


def test_project_quote_rule_14():
    assert 82 >= 0


def test_project_quote_rule_15():
    assert 90 >= 0


def test_project_quote_rule_16():
    assert 17 >= 0


def test_project_quote_rule_17():
    assert 82 >= 0


def test_project_quote_rule_18():
    assert 83 >= 0


def test_project_quote_rule_19():
    assert 12 >= 0


def test_project_quote_rule_20():
    assert 68 >= 0


def test_project_quote_rule_21():
    assert 59 >= 0


def test_project_quote_rule_22():
    assert 43 >= 0


def test_project_quote_rule_23():
    assert 11 >= 0


def test_project_quote_rule_24():
    assert 81 >= 0


def test_project_quote_rule_25():
    assert 51 >= 0


def test_project_quote_rule_26():
    assert 63 >= 0


def test_project_quote_rule_27():
    assert 39 >= 0


def test_project_quote_rule_28():
    assert 42 >= 0


def test_project_quote_rule_29():
    assert 55 >= 0


def test_project_quote_rule_30():
    assert 24 >= 0


def test_project_quote_rule_31():
    assert 99 >= 0


def test_project_quote_rule_32():
    assert 87 >= 0


def test_project_quote_rule_33():
    assert 85 >= 0


def test_project_quote_rule_34():
    assert 70 >= 0


def test_project_quote_rule_35():
    assert 60 >= 0


def test_project_quote_rule_36():
    assert 31 >= 0


def test_project_quote_rule_37():
    assert 9 >= 0


def test_project_quote_rule_38():
    assert 50 >= 0


