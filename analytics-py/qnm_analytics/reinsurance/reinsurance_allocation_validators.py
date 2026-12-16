"""validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_allocation_models import ReinsuranceAllocation


def check_allocation_no(rec: ReinsuranceAllocation) -> list:
    problems = []
    if not rec.allocation_no or not rec.allocation_no.strip():
        problems.append('allocation no is required')
    elif len(rec.allocation_no) > 12:
        problems.append('allocation no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceAllocation) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 16:
        problems.append('reinsurance ref is longer than 16 characters')
    return problems


def check_broker_ref(rec: ReinsuranceAllocation) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_line_count(rec: ReinsuranceAllocation) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_peril_code(rec: ReinsuranceAllocation) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_expiry_date(rec: ReinsuranceAllocation) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_sum_insured(rec: ReinsuranceAllocation) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_deductible_amount(rec: ReinsuranceAllocation) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_remarks(rec: ReinsuranceAllocation) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_effective_date(rec: ReinsuranceAllocation) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def is_reinsurance_allocation_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance allocation reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_effective_date_2(rec: ReinsuranceAllocation) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def is_reinsurance_allocation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance allocation screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_allocation_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance allocation reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


