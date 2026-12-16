"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_slip_models import ReinsuranceSlip


def check_slip_no(rec: ReinsuranceSlip) -> list:
    problems = []
    if not rec.slip_no or not rec.slip_no.strip():
        problems.append('slip no is required')
    elif len(rec.slip_no) > 12:
        problems.append('slip no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceSlip) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 16:
        problems.append('reinsurance ref is longer than 16 characters')
    return problems


def check_gross_amount(rec: ReinsuranceSlip) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_peril_code(rec: ReinsuranceSlip) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_cargo_class(rec: ReinsuranceSlip) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_contact_email(rec: ReinsuranceSlip) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_reserve_amount(rec: ReinsuranceSlip) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_vessel_name(rec: ReinsuranceSlip) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_settlement_date(rec: ReinsuranceSlip) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_approved_flag(rec: ReinsuranceSlip) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_container_count(rec: ReinsuranceSlip) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_settlement_date_2(rec: ReinsuranceSlip) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def is_reinsurance_slip_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance slip enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


