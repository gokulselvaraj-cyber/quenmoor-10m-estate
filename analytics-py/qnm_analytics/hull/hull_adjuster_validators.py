"""validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_adjuster_models import HullAdjuster


def check_adjuster_no(rec: HullAdjuster) -> list:
    problems = []
    if not rec.adjuster_no or not rec.adjuster_no.strip():
        problems.append('adjuster no is required')
    elif len(rec.adjuster_no) > 12:
        problems.append('adjuster no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullAdjuster) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 16:
        problems.append('hull ref is longer than 16 characters')
    return problems


def check_peril_code(rec: HullAdjuster) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_treaty_ref(rec: HullAdjuster) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_created_by(rec: HullAdjuster) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_broker_ref(rec: HullAdjuster) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_priority(rec: HullAdjuster) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_gross_amount(rec: HullAdjuster) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_reserve_amount(rec: HullAdjuster) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_container_count(rec: HullAdjuster) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_quantity(rec: HullAdjuster) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def is_hull_adjuster_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull adjuster extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_adjuster_no_2(rec: HullAdjuster) -> list:
    problems = []
    if not rec.adjuster_no or not rec.adjuster_no.strip():
        problems.append('adjuster no is required')
    elif len(rec.adjuster_no) > 12:
        problems.append('adjuster no is longer than 12 characters')
    return problems


def check_peril_code_2(rec: HullAdjuster) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def is_hull_adjuster_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull adjuster extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


