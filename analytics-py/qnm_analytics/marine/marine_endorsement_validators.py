"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_endorsement_models import MarineEndorsement


def check_endorsement_no(rec: MarineEndorsement) -> list:
    problems = []
    if not rec.endorsement_no or not rec.endorsement_no.strip():
        problems.append('endorsement no is required')
    elif len(rec.endorsement_no) > 12:
        problems.append('endorsement no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineEndorsement) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 16:
        problems.append('marine ref is longer than 16 characters')
    return problems


def check_lien_flag(rec: MarineEndorsement) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_rate_pct(rec: MarineEndorsement) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_treaty_ref(rec: MarineEndorsement) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_expiry_date(rec: MarineEndorsement) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_tax_amount(rec: MarineEndorsement) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_line_count(rec: MarineEndorsement) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_deductible_amount(rec: MarineEndorsement) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_broker_ref(rec: MarineEndorsement) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def is_marine_endorsement_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine endorsement enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_endorsement_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine endorsement screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_endorsement_no_2(rec: MarineEndorsement) -> list:
    problems = []
    if not rec.endorsement_no or not rec.endorsement_no.strip():
        problems.append('endorsement no is required')
    elif len(rec.endorsement_no) > 12:
        problems.append('endorsement no is longer than 12 characters')
    return problems


def check_lien_flag_2(rec: MarineEndorsement) -> list:
    problems = []
    pass  # flags are always valid
    return problems


