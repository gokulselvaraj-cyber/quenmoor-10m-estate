"""validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_peril_models import LiabilityPeril


def check_peril_no(rec: LiabilityPeril) -> list:
    problems = []
    if not rec.peril_no or not rec.peril_no.strip():
        problems.append('peril no is required')
    elif len(rec.peril_no) > 12:
        problems.append('peril no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityPeril) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 16:
        problems.append('liability ref is longer than 16 characters')
    return problems


def check_treaty_ref(rec: LiabilityPeril) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_contact_email(rec: LiabilityPeril) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_remarks(rec: LiabilityPeril) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_priority(rec: LiabilityPeril) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_status_code(rec: LiabilityPeril) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_insured_name(rec: LiabilityPeril) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_rate_pct(rec: LiabilityPeril) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_line_count(rec: LiabilityPeril) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_approved_flag(rec: LiabilityPeril) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_peril_no_2(rec: LiabilityPeril) -> list:
    problems = []
    if not rec.peril_no or not rec.peril_no.strip():
        problems.append('peril no is required')
    elif len(rec.peril_no) > 12:
        problems.append('peril no is longer than 12 characters')
    return problems


def is_liability_peril_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability peril archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_peril_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability peril allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_peril_no_3(rec: LiabilityPeril) -> list:
    problems = []
    if not rec.peril_no or not rec.peril_no.strip():
        problems.append('peril no is required')
    elif len(rec.peril_no) > 12:
        problems.append('peril no is longer than 12 characters')
    return problems


def is_liability_peril_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability peril enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_priority_2(rec: LiabilityPeril) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_rate_pct_2(rec: LiabilityPeril) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_liability_ref_2(rec: LiabilityPeril) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 16:
        problems.append('liability ref is longer than 16 characters')
    return problems


def is_liability_peril_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability peril allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


