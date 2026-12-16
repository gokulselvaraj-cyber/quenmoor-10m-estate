"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_salvage_models import InlandSalvage


def check_salvage_no(rec: InlandSalvage) -> list:
    problems = []
    if not rec.salvage_no or not rec.salvage_no.strip():
        problems.append('salvage no is required')
    elif len(rec.salvage_no) > 12:
        problems.append('salvage no is longer than 12 characters')
    return problems


def check_inland_ref(rec: InlandSalvage) -> list:
    problems = []
    if not rec.inland_ref or not rec.inland_ref.strip():
        problems.append('inland ref is required')
    elif len(rec.inland_ref) > 12:
        problems.append('inland ref is longer than 12 characters')
    return problems


def check_status_code(rec: InlandSalvage) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_gross_weight_kg(rec: InlandSalvage) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_insured_name(rec: InlandSalvage) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_approved_flag(rec: InlandSalvage) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_amount(rec: InlandSalvage) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_treaty_ref(rec: InlandSalvage) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_line_count(rec: InlandSalvage) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_settlement_date(rec: InlandSalvage) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_cancelled_flag(rec: InlandSalvage) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_cargo_class(rec: InlandSalvage) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_tax_amount(rec: InlandSalvage) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


