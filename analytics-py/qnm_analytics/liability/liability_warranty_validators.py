"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_warranty_models import LiabilityWarranty


def check_warranty_no(rec: LiabilityWarranty) -> list:
    problems = []
    if not rec.warranty_no or not rec.warranty_no.strip():
        problems.append('warranty no is required')
    elif len(rec.warranty_no) > 12:
        problems.append('warranty no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityWarranty) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 12:
        problems.append('liability ref is longer than 12 characters')
    return problems


def check_created_by(rec: LiabilityWarranty) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_deductible_amount(rec: LiabilityWarranty) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_port_of_loading(rec: LiabilityWarranty) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_reserve_amount(rec: LiabilityWarranty) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_cancelled_flag(rec: LiabilityWarranty) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_status_code(rec: LiabilityWarranty) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_gross_weight_kg(rec: LiabilityWarranty) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_settlement_date(rec: LiabilityWarranty) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_settlement_date_2(rec: LiabilityWarranty) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def is_liability_warranty_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability warranty flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_warranty_no_2(rec: LiabilityWarranty) -> list:
    problems = []
    if not rec.warranty_no or not rec.warranty_no.strip():
        problems.append('warranty no is required')
    elif len(rec.warranty_no) > 12:
        problems.append('warranty no is longer than 12 characters')
    return problems


