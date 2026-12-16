"""validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_tariff_models import CargoTariff


def check_tariff_no(rec: CargoTariff) -> list:
    problems = []
    if not rec.tariff_no or not rec.tariff_no.strip():
        problems.append('tariff no is required')
    elif len(rec.tariff_no) > 12:
        problems.append('tariff no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoTariff) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 12:
        problems.append('cargo ref is longer than 12 characters')
    return problems


def check_effective_date(rec: CargoTariff) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_reserve_amount(rec: CargoTariff) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_cargo_class(rec: CargoTariff) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_line_count(rec: CargoTariff) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_settlement_date(rec: CargoTariff) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_tax_amount(rec: CargoTariff) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_gross_weight_kg(rec: CargoTariff) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_expiry_date(rec: CargoTariff) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_voyage_ref(rec: CargoTariff) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_currency_code(rec: CargoTariff) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_expiry_date_2(rec: CargoTariff) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def is_cargo_tariff_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo tariff reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_tax_amount_2(rec: CargoTariff) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_line_count_2(rec: CargoTariff) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_expiry_date_3(rec: CargoTariff) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_line_count_3(rec: CargoTariff) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_effective_date_2(rec: CargoTariff) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def is_cargo_tariff_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo tariff screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


