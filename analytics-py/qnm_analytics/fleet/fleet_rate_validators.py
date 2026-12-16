"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_rate_models import FleetRate


def check_rate_no(rec: FleetRate) -> list:
    problems = []
    if not rec.rate_no or not rec.rate_no.strip():
        problems.append('rate no is required')
    elif len(rec.rate_no) > 12:
        problems.append('rate no is longer than 12 characters')
    return problems


def check_fleet_ref(rec: FleetRate) -> list:
    problems = []
    if not rec.fleet_ref or not rec.fleet_ref.strip():
        problems.append('fleet ref is required')
    elif len(rec.fleet_ref) > 12:
        problems.append('fleet ref is longer than 12 characters')
    return problems


def check_updated_ts(rec: FleetRate) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_insured_name(rec: FleetRate) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_deductible_amount(rec: FleetRate) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_line_count(rec: FleetRate) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_tax_amount(rec: FleetRate) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_status_code(rec: FleetRate) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_gross_weight_kg(rec: FleetRate) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def is_fleet_rate_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet rate posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_rate_no_2(rec: FleetRate) -> list:
    problems = []
    if not rec.rate_no or not rec.rate_no.strip():
        problems.append('rate no is required')
    elif len(rec.rate_no) > 12:
        problems.append('rate no is longer than 12 characters')
    return problems


def check_fleet_ref_2(rec: FleetRate) -> list:
    problems = []
    if not rec.fleet_ref or not rec.fleet_ref.strip():
        problems.append('fleet ref is required')
    elif len(rec.fleet_ref) > 12:
        problems.append('fleet ref is longer than 12 characters')
    return problems


def check_updated_ts_2(rec: FleetRate) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def is_fleet_rate_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet rate reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_rate_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet rate reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_rate_no_3(rec: FleetRate) -> list:
    problems = []
    if not rec.rate_no or not rec.rate_no.strip():
        problems.append('rate no is required')
    elif len(rec.rate_no) > 12:
        problems.append('rate no is longer than 12 characters')
    return problems


def check_deductible_amount_2(rec: FleetRate) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


