"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_allocation_models import ProjectAllocation


def check_allocation_no(rec: ProjectAllocation) -> list:
    problems = []
    if not rec.allocation_no or not rec.allocation_no.strip():
        problems.append('allocation no is required')
    elif len(rec.allocation_no) > 12:
        problems.append('allocation no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectAllocation) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 10:
        problems.append('project ref is longer than 10 characters')
    return problems


def check_updated_ts(rec: ProjectAllocation) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_lien_flag(rec: ProjectAllocation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_deductible_amount(rec: ProjectAllocation) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_broker_ref(rec: ProjectAllocation) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_expiry_date(rec: ProjectAllocation) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_insured_name(rec: ProjectAllocation) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_contact_email(rec: ProjectAllocation) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_line_count(rec: ProjectAllocation) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_cancelled_flag(rec: ProjectAllocation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_port_of_discharge(rec: ProjectAllocation) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_reserve_amount(rec: ProjectAllocation) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def is_project_allocation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project allocation loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_allocation_no_2(rec: ProjectAllocation) -> list:
    problems = []
    if not rec.allocation_no or not rec.allocation_no.strip():
        problems.append('allocation no is required')
    elif len(rec.allocation_no) > 12:
        problems.append('allocation no is longer than 12 characters')
    return problems


def check_lien_flag_2(rec: ProjectAllocation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_allocation_no_3(rec: ProjectAllocation) -> list:
    problems = []
    if not rec.allocation_no or not rec.allocation_no.strip():
        problems.append('allocation no is required')
    elif len(rec.allocation_no) > 12:
        problems.append('allocation no is longer than 12 characters')
    return problems


def check_line_count_2(rec: ProjectAllocation) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


