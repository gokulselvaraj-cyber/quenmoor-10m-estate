"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_exposure_models import ReinsuranceExposure


def check_exposure_no(rec: ReinsuranceExposure) -> list:
    problems = []
    if not rec.exposure_no or not rec.exposure_no.strip():
        problems.append('exposure no is required')
    elif len(rec.exposure_no) > 12:
        problems.append('exposure no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceExposure) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 10:
        problems.append('reinsurance ref is longer than 10 characters')
    return problems


def check_approved_flag(rec: ReinsuranceExposure) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_settlement_date(rec: ReinsuranceExposure) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_contact_email(rec: ReinsuranceExposure) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_peril_code(rec: ReinsuranceExposure) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_cancelled_flag(rec: ReinsuranceExposure) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_reserve_amount(rec: ReinsuranceExposure) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_currency_code(rec: ReinsuranceExposure) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_deductible_amount(rec: ReinsuranceExposure) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_surveyor_ref(rec: ReinsuranceExposure) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_tax_amount(rec: ReinsuranceExposure) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_rate_pct(rec: ReinsuranceExposure) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def is_reinsurance_exposure_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance exposure flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_exposure_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance exposure re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_rate_pct_2(rec: ReinsuranceExposure) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


