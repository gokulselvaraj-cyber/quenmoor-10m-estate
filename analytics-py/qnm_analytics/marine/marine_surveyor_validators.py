"""validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_surveyor_models import MarineSurveyor


def check_surveyor_no(rec: MarineSurveyor) -> list:
    problems = []
    if not rec.surveyor_no or not rec.surveyor_no.strip():
        problems.append('surveyor no is required')
    elif len(rec.surveyor_no) > 12:
        problems.append('surveyor no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineSurveyor) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 16:
        problems.append('marine ref is longer than 16 characters')
    return problems


def check_country_code(rec: MarineSurveyor) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_effective_date(rec: MarineSurveyor) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_status_code(rec: MarineSurveyor) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_cargo_class(rec: MarineSurveyor) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_voyage_ref(rec: MarineSurveyor) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_settlement_date(rec: MarineSurveyor) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_sum_insured(rec: MarineSurveyor) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_surveyor_ref(rec: MarineSurveyor) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_surveyor_no_2(rec: MarineSurveyor) -> list:
    problems = []
    if not rec.surveyor_no or not rec.surveyor_no.strip():
        problems.append('surveyor no is required')
    elif len(rec.surveyor_no) > 12:
        problems.append('surveyor no is longer than 12 characters')
    return problems


def check_cargo_class_2(rec: MarineSurveyor) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def is_marine_surveyor_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine surveyor allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_surveyor_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine surveyor screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_surveyor_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine surveyor screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_effective_date_2(rec: MarineSurveyor) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_status_code_2(rec: MarineSurveyor) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def is_marine_surveyor_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine surveyor approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_surveyor_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine surveyor archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


