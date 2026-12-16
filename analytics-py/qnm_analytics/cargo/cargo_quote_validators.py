"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_quote_models import CargoQuote


def check_quote_no(rec: CargoQuote) -> list:
    problems = []
    if not rec.quote_no or not rec.quote_no.strip():
        problems.append('quote no is required')
    elif len(rec.quote_no) > 12:
        problems.append('quote no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoQuote) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 12:
        problems.append('cargo ref is longer than 12 characters')
    return problems


def check_country_code(rec: CargoQuote) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_gross_weight_kg(rec: CargoQuote) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_container_count(rec: CargoQuote) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_effective_date(rec: CargoQuote) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_expiry_date(rec: CargoQuote) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_tax_amount(rec: CargoQuote) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_deductible_amount(rec: CargoQuote) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


