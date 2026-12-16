"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_insured_models import HullInsured


def check_insured_no(rec: HullInsured) -> list:
    problems = []
    if not rec.insured_no or not rec.insured_no.strip():
        problems.append('insured no is required')
    elif len(rec.insured_no) > 12:
        problems.append('insured no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullInsured) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 16:
        problems.append('hull ref is longer than 16 characters')
    return problems


def check_updated_ts(rec: HullInsured) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_remarks(rec: HullInsured) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_container_count(rec: HullInsured) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_quantity(rec: HullInsured) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_expiry_date(rec: HullInsured) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_rate_pct(rec: HullInsured) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_cargo_class(rec: HullInsured) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_lien_flag(rec: HullInsured) -> list:
    problems = []
    pass  # flags are always valid
    return problems


