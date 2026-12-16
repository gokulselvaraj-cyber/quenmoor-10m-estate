"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_payment_models import InlandPayment


def check_payment_no(rec: InlandPayment) -> list:
    problems = []
    if not rec.payment_no or not rec.payment_no.strip():
        problems.append('payment no is required')
    elif len(rec.payment_no) > 12:
        problems.append('payment no is longer than 12 characters')
    return problems


def check_inland_ref(rec: InlandPayment) -> list:
    problems = []
    if not rec.inland_ref or not rec.inland_ref.strip():
        problems.append('inland ref is required')
    elif len(rec.inland_ref) > 10:
        problems.append('inland ref is longer than 10 characters')
    return problems


def check_created_ts(rec: InlandPayment) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_port_of_loading(rec: InlandPayment) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_gross_weight_kg(rec: InlandPayment) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_status_code(rec: InlandPayment) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_effective_date(rec: InlandPayment) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_priority(rec: InlandPayment) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_tax_amount(rec: InlandPayment) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_rate_pct(rec: InlandPayment) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_treaty_ref(rec: InlandPayment) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_status_code_2(rec: InlandPayment) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_effective_date_2(rec: InlandPayment) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_port_of_loading_2(rec: InlandPayment) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_tax_amount_2(rec: InlandPayment) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def is_inland_payment_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland payment approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_tax_amount_3(rec: InlandPayment) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


