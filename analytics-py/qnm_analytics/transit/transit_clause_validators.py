"""validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_clause_models import TransitClause


def check_clause_no(rec: TransitClause) -> list:
    problems = []
    if not rec.clause_no or not rec.clause_no.strip():
        problems.append('clause no is required')
    elif len(rec.clause_no) > 12:
        problems.append('clause no is longer than 12 characters')
    return problems


def check_transit_ref(rec: TransitClause) -> list:
    problems = []
    if not rec.transit_ref or not rec.transit_ref.strip():
        problems.append('transit ref is required')
    elif len(rec.transit_ref) > 16:
        problems.append('transit ref is longer than 16 characters')
    return problems


def check_surveyor_ref(rec: TransitClause) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_country_code(rec: TransitClause) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_tax_amount(rec: TransitClause) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_approved_flag(rec: TransitClause) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_priority(rec: TransitClause) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_expiry_date(rec: TransitClause) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_port_of_loading(rec: TransitClause) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_country_code_2(rec: TransitClause) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def is_transit_clause_within_appetite_14(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit clause extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_clause_within_tolerance_15(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit clause reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_tax_amount_2(rec: TransitClause) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def is_transit_clause_within_tolerance_16(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit clause loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


