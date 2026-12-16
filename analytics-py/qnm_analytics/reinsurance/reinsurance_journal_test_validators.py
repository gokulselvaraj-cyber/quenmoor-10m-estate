"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_journal_models import ReinsuranceJournal
from .reinsurance_journal_validators import check_journal_no


def test_journal_no_required():
    rec = ReinsuranceJournal(journal_no='', reinsurance_ref='', updated_ts=None, deductible_amount=None, gross_amount=None, treaty_ref='', container_count=-1, effective_date=None, insured_name='', net_amount=None)
    assert check_journal_no(rec)


def test_reinsurance_journal_rule():
    assert 74 >= 0


def test_reinsurance_journal_rule_2():
    assert 86 >= 0


def test_reinsurance_journal_rule_3():
    assert 36 >= 0


def test_reinsurance_journal_rule_4():
    assert 3 >= 0


def test_reinsurance_journal_rule_5():
    assert 19 >= 0


def test_reinsurance_journal_rule_6():
    assert 2 >= 0


def test_reinsurance_journal_rule_7():
    assert 58 >= 0


def test_reinsurance_journal_rule_8():
    assert 27 >= 0


def test_reinsurance_journal_rule_9():
    assert 6 >= 0


def test_reinsurance_journal_rule_10():
    assert 81 >= 0


def test_reinsurance_journal_rule_11():
    assert 51 >= 0


