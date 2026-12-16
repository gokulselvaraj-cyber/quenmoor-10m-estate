"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_treaty_models import CargoTreaty


def check_treaty_no(rec: CargoTreaty) -> list:
    problems = []
    if not rec.treaty_no or not rec.treaty_no.strip():
        problems.append('treaty no is required')
    elif len(rec.treaty_no) > 12:
        problems.append('treaty no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoTreaty) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 10:
        problems.append('cargo ref is longer than 10 characters')
    return problems


def check_created_ts(rec: CargoTreaty) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_effective_date(rec: CargoTreaty) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_voyage_ref(rec: CargoTreaty) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_currency_code(rec: CargoTreaty) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_updated_ts(rec: CargoTreaty) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_rate_pct(rec: CargoTreaty) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_reserve_amount(rec: CargoTreaty) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


