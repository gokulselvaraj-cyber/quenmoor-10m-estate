"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_clause_models import InlandClause


def check_clause_no(rec: InlandClause) -> list:
    problems = []
    if not rec.clause_no or not rec.clause_no.strip():
        problems.append('clause no is required')
    elif len(rec.clause_no) > 12:
        problems.append('clause no is longer than 12 characters')
    return problems


def check_inland_ref(rec: InlandClause) -> list:
    problems = []
    if not rec.inland_ref or not rec.inland_ref.strip():
        problems.append('inland ref is required')
    elif len(rec.inland_ref) > 16:
        problems.append('inland ref is longer than 16 characters')
    return problems


def check_expiry_date(rec: InlandClause) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_approved_flag(rec: InlandClause) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_cancelled_flag(rec: InlandClause) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_tax_amount(rec: InlandClause) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_effective_date(rec: InlandClause) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_port_of_discharge(rec: InlandClause) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_voyage_ref(rec: InlandClause) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_updated_ts(rec: InlandClause) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


