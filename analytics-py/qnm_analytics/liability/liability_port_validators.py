"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_port_models import LiabilityPort


def check_port_no(rec: LiabilityPort) -> list:
    problems = []
    if not rec.port_no or not rec.port_no.strip():
        problems.append('port no is required')
    elif len(rec.port_no) > 12:
        problems.append('port no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityPort) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 12:
        problems.append('liability ref is longer than 12 characters')
    return problems


def check_created_ts(rec: LiabilityPort) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_quantity(rec: LiabilityPort) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_effective_date(rec: LiabilityPort) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_created_by(rec: LiabilityPort) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_voyage_ref(rec: LiabilityPort) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_peril_code(rec: LiabilityPort) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_insured_name(rec: LiabilityPort) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_line_count(rec: LiabilityPort) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def is_liability_port_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability port recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_port_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability port reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_port_no_2(rec: LiabilityPort) -> list:
    problems = []
    if not rec.port_no or not rec.port_no.strip():
        problems.append('port no is required')
    elif len(rec.port_no) > 12:
        problems.append('port no is longer than 12 characters')
    return problems


