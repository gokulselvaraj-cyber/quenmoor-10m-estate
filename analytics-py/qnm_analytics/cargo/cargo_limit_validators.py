"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_limit_models import CargoLimit


def check_limit_no(rec: CargoLimit) -> list:
    problems = []
    if not rec.limit_no or not rec.limit_no.strip():
        problems.append('limit no is required')
    elif len(rec.limit_no) > 12:
        problems.append('limit no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoLimit) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 10:
        problems.append('cargo ref is longer than 10 characters')
    return problems


def check_country_code(rec: CargoLimit) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_insured_name(rec: CargoLimit) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_line_count(rec: CargoLimit) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_tax_amount(rec: CargoLimit) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_cancelled_flag(rec: CargoLimit) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_status_code(rec: CargoLimit) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_contact_email(rec: CargoLimit) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_vessel_name(rec: CargoLimit) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_sum_insured(rec: CargoLimit) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_limit_no_2(rec: CargoLimit) -> list:
    problems = []
    if not rec.limit_no or not rec.limit_no.strip():
        problems.append('limit no is required')
    elif len(rec.limit_no) > 12:
        problems.append('limit no is longer than 12 characters')
    return problems


def check_line_count_2(rec: CargoLimit) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def is_cargo_limit_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo limit screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_cargo_ref_2(rec: CargoLimit) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 10:
        problems.append('cargo ref is longer than 10 characters')
    return problems


def check_line_count_3(rec: CargoLimit) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def is_cargo_limit_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo limit recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_sum_insured_2(rec: CargoLimit) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def is_cargo_limit_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo limit posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


