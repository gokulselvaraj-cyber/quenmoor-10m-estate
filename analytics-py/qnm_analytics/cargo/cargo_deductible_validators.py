"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_deductible_models import CargoDeductible


def check_deductible_no(rec: CargoDeductible) -> list:
    problems = []
    if not rec.deductible_no or not rec.deductible_no.strip():
        problems.append('deductible no is required')
    elif len(rec.deductible_no) > 12:
        problems.append('deductible no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoDeductible) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 10:
        problems.append('cargo ref is longer than 10 characters')
    return problems


def check_effective_date(rec: CargoDeductible) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_created_by(rec: CargoDeductible) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_container_count(rec: CargoDeductible) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_updated_ts(rec: CargoDeductible) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_surveyor_ref(rec: CargoDeductible) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_cancelled_flag(rec: CargoDeductible) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_rate_pct(rec: CargoDeductible) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


