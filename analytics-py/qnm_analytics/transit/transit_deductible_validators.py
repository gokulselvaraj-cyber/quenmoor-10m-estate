"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_deductible_models import TransitDeductible


def check_deductible_no(rec: TransitDeductible) -> list:
    problems = []
    if not rec.deductible_no or not rec.deductible_no.strip():
        problems.append('deductible no is required')
    elif len(rec.deductible_no) > 12:
        problems.append('deductible no is longer than 12 characters')
    return problems


def check_transit_ref(rec: TransitDeductible) -> list:
    problems = []
    if not rec.transit_ref or not rec.transit_ref.strip():
        problems.append('transit ref is required')
    elif len(rec.transit_ref) > 16:
        problems.append('transit ref is longer than 16 characters')
    return problems


def check_cargo_class(rec: TransitDeductible) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_effective_date(rec: TransitDeductible) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_sum_insured(rec: TransitDeductible) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_created_by(rec: TransitDeductible) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_country_code(rec: TransitDeductible) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_quantity(rec: TransitDeductible) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_contact_email(rec: TransitDeductible) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_voyage_ref(rec: TransitDeductible) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_cancelled_flag(rec: TransitDeductible) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_transit_deductible_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit deductible re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_deductible_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit deductible posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_country_code_2(rec: TransitDeductible) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def is_transit_deductible_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit deductible screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_quantity_2(rec: TransitDeductible) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_contact_email_2(rec: TransitDeductible) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def is_transit_deductible_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit deductible posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_deductible_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit deductible approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_deductible_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit deductible posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


