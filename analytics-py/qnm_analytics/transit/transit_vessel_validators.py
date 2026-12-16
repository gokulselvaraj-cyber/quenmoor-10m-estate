"""validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_vessel_models import TransitVessel


def check_vessel_no(rec: TransitVessel) -> list:
    problems = []
    if not rec.vessel_no or not rec.vessel_no.strip():
        problems.append('vessel no is required')
    elif len(rec.vessel_no) > 12:
        problems.append('vessel no is longer than 12 characters')
    return problems


def check_transit_ref(rec: TransitVessel) -> list:
    problems = []
    if not rec.transit_ref or not rec.transit_ref.strip():
        problems.append('transit ref is required')
    elif len(rec.transit_ref) > 10:
        problems.append('transit ref is longer than 10 characters')
    return problems


def check_effective_date(rec: TransitVessel) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_country_code(rec: TransitVessel) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_peril_code(rec: TransitVessel) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_reserve_amount(rec: TransitVessel) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_contact_email(rec: TransitVessel) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_created_ts(rec: TransitVessel) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_cancelled_flag(rec: TransitVessel) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_transit_vessel_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit vessel reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_peril_code_2(rec: TransitVessel) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def is_transit_vessel_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit vessel posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


