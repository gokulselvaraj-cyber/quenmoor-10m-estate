"""validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_currency_models import ReinsuranceCurrency


def check_currency_no(rec: ReinsuranceCurrency) -> list:
    problems = []
    if not rec.currency_no or not rec.currency_no.strip():
        problems.append('currency no is required')
    elif len(rec.currency_no) > 12:
        problems.append('currency no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceCurrency) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 10:
        problems.append('reinsurance ref is longer than 10 characters')
    return problems


def check_treaty_ref(rec: ReinsuranceCurrency) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_updated_ts(rec: ReinsuranceCurrency) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_settlement_date(rec: ReinsuranceCurrency) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_priority(rec: ReinsuranceCurrency) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_insured_name(rec: ReinsuranceCurrency) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_voyage_ref(rec: ReinsuranceCurrency) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_gross_weight_kg(rec: ReinsuranceCurrency) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_line_count(rec: ReinsuranceCurrency) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_currency_code(rec: ReinsuranceCurrency) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def is_reinsurance_currency_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance currency loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_insured_name_2(rec: ReinsuranceCurrency) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def is_reinsurance_currency_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance currency flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_currency_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance currency flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_currency_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance currency approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_currency_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance currency reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


