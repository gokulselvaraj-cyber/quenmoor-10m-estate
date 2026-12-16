"""validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_commission_models import ProjectCommission


def check_commission_no(rec: ProjectCommission) -> list:
    problems = []
    if not rec.commission_no or not rec.commission_no.strip():
        problems.append('commission no is required')
    elif len(rec.commission_no) > 12:
        problems.append('commission no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectCommission) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 12:
        problems.append('project ref is longer than 12 characters')
    return problems


def check_net_amount(rec: ProjectCommission) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_sum_insured(rec: ProjectCommission) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_created_ts(rec: ProjectCommission) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_lien_flag(rec: ProjectCommission) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_quantity(rec: ProjectCommission) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_surveyor_ref(rec: ProjectCommission) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_settlement_date(rec: ProjectCommission) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_effective_date(rec: ProjectCommission) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_sum_insured_2(rec: ProjectCommission) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_sum_insured_3(rec: ProjectCommission) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_created_ts_2(rec: ProjectCommission) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def is_project_commission_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project commission posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_commission_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project commission allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_commission_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project commission posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_net_amount_2(rec: ProjectCommission) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


