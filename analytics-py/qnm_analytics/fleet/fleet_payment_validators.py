"""validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_payment_models import FleetPayment


def check_payment_no(rec: FleetPayment) -> list:
    problems = []
    if not rec.payment_no or not rec.payment_no.strip():
        problems.append('payment no is required')
    elif len(rec.payment_no) > 12:
        problems.append('payment no is longer than 12 characters')
    return problems


def check_fleet_ref(rec: FleetPayment) -> list:
    problems = []
    if not rec.fleet_ref or not rec.fleet_ref.strip():
        problems.append('fleet ref is required')
    elif len(rec.fleet_ref) > 10:
        problems.append('fleet ref is longer than 10 characters')
    return problems


def check_lien_flag(rec: FleetPayment) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_line_count(rec: FleetPayment) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_peril_code(rec: FleetPayment) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_treaty_ref(rec: FleetPayment) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_gross_amount(rec: FleetPayment) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_container_count(rec: FleetPayment) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_approved_flag(rec: FleetPayment) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_effective_date(rec: FleetPayment) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_cancelled_flag(rec: FleetPayment) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_cargo_class(rec: FleetPayment) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


