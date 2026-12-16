"""validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_settlement_models import ProjectSettlement


def check_settlement_no(rec: ProjectSettlement) -> list:
    problems = []
    if not rec.settlement_no or not rec.settlement_no.strip():
        problems.append('settlement no is required')
    elif len(rec.settlement_no) > 12:
        problems.append('settlement no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectSettlement) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 16:
        problems.append('project ref is longer than 16 characters')
    return problems


def check_surveyor_ref(rec: ProjectSettlement) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_sum_insured(rec: ProjectSettlement) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_created_ts(rec: ProjectSettlement) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_deductible_amount(rec: ProjectSettlement) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_voyage_ref(rec: ProjectSettlement) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_currency_code(rec: ProjectSettlement) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_gross_weight_kg(rec: ProjectSettlement) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_gross_amount(rec: ProjectSettlement) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def is_project_settlement_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project settlement reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_settlement_no_2(rec: ProjectSettlement) -> list:
    problems = []
    if not rec.settlement_no or not rec.settlement_no.strip():
        problems.append('settlement no is required')
    elif len(rec.settlement_no) > 12:
        problems.append('settlement no is longer than 12 characters')
    return problems


def check_gross_amount_2(rec: ProjectSettlement) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def is_project_settlement_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project settlement loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_project_ref_2(rec: ProjectSettlement) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 16:
        problems.append('project ref is longer than 16 characters')
    return problems


def is_project_settlement_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project settlement reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


