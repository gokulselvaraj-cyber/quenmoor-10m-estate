"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_settlement_models import CargoSettlement


def check_settlement_no(rec: CargoSettlement) -> list:
    problems = []
    if not rec.settlement_no or not rec.settlement_no.strip():
        problems.append('settlement no is required')
    elif len(rec.settlement_no) > 12:
        problems.append('settlement no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoSettlement) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 12:
        problems.append('cargo ref is longer than 12 characters')
    return problems


def check_sum_insured(rec: CargoSettlement) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_voyage_ref(rec: CargoSettlement) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_tax_amount(rec: CargoSettlement) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_updated_ts(rec: CargoSettlement) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_cancelled_flag(rec: CargoSettlement) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_settlement_date(rec: CargoSettlement) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_treaty_ref(rec: CargoSettlement) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_deductible_amount(rec: CargoSettlement) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


