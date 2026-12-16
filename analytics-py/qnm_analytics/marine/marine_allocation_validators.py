"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_allocation_models import MarineAllocation


def check_allocation_no(rec: MarineAllocation) -> list:
    problems = []
    if not rec.allocation_no or not rec.allocation_no.strip():
        problems.append('allocation no is required')
    elif len(rec.allocation_no) > 12:
        problems.append('allocation no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineAllocation) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 16:
        problems.append('marine ref is longer than 16 characters')
    return problems


def check_status_code(rec: MarineAllocation) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_gross_amount(rec: MarineAllocation) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_cancelled_flag(rec: MarineAllocation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_surveyor_ref(rec: MarineAllocation) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_settlement_date(rec: MarineAllocation) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_priority(rec: MarineAllocation) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_quantity(rec: MarineAllocation) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_vessel_name(rec: MarineAllocation) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_contact_email(rec: MarineAllocation) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


