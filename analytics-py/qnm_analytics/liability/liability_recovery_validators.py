"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_recovery_models import LiabilityRecovery


def check_recovery_no(rec: LiabilityRecovery) -> list:
    problems = []
    if not rec.recovery_no or not rec.recovery_no.strip():
        problems.append('recovery no is required')
    elif len(rec.recovery_no) > 12:
        problems.append('recovery no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityRecovery) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 16:
        problems.append('liability ref is longer than 16 characters')
    return problems


def check_port_of_loading(rec: LiabilityRecovery) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_effective_date(rec: LiabilityRecovery) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_updated_ts(rec: LiabilityRecovery) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_approved_flag(rec: LiabilityRecovery) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_deductible_amount(rec: LiabilityRecovery) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_created_by(rec: LiabilityRecovery) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_priority(rec: LiabilityRecovery) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def is_liability_recovery_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability recovery loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_approved_flag_2(rec: LiabilityRecovery) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_liability_recovery_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability recovery extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_recovery_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability recovery reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_recovery_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability recovery reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_recovery_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability recovery posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_recovery_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability recovery screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_recovery_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability recovery reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_recovery_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability recovery reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_updated_ts_2(rec: LiabilityRecovery) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


