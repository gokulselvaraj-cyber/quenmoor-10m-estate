"""validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_carrier_models import HullCarrier


def check_carrier_no(rec: HullCarrier) -> list:
    problems = []
    if not rec.carrier_no or not rec.carrier_no.strip():
        problems.append('carrier no is required')
    elif len(rec.carrier_no) > 12:
        problems.append('carrier no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullCarrier) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 12:
        problems.append('hull ref is longer than 12 characters')
    return problems


def check_created_by(rec: HullCarrier) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_peril_code(rec: HullCarrier) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_gross_amount(rec: HullCarrier) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_line_count(rec: HullCarrier) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_treaty_ref(rec: HullCarrier) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_cancelled_flag(rec: HullCarrier) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_insured_name(rec: HullCarrier) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_expiry_date(rec: HullCarrier) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_cargo_class(rec: HullCarrier) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_lien_flag(rec: HullCarrier) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_effective_date(rec: HullCarrier) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def is_hull_carrier_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull carrier archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_expiry_date_2(rec: HullCarrier) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_created_by_2(rec: HullCarrier) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_created_by_3(rec: HullCarrier) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_insured_name_2(rec: HullCarrier) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_effective_date_2(rec: HullCarrier) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


