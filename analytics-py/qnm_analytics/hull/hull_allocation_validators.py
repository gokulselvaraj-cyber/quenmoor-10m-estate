"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_allocation_models import HullAllocation


def check_allocation_no(rec: HullAllocation) -> list:
    problems = []
    if not rec.allocation_no or not rec.allocation_no.strip():
        problems.append('allocation no is required')
    elif len(rec.allocation_no) > 12:
        problems.append('allocation no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullAllocation) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 12:
        problems.append('hull ref is longer than 12 characters')
    return problems


def check_net_amount(rec: HullAllocation) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_reserve_amount(rec: HullAllocation) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_cargo_class(rec: HullAllocation) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_effective_date(rec: HullAllocation) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_country_code(rec: HullAllocation) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_approved_flag(rec: HullAllocation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_cancelled_flag(rec: HullAllocation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_quantity(rec: HullAllocation) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_priority(rec: HullAllocation) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_insured_name(rec: HullAllocation) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_cargo_class_2(rec: HullAllocation) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def is_hull_allocation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull allocation validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


