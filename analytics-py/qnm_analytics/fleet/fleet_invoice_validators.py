"""validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_invoice_models import FleetInvoice


def check_invoice_no(rec: FleetInvoice) -> list:
    problems = []
    if not rec.invoice_no or not rec.invoice_no.strip():
        problems.append('invoice no is required')
    elif len(rec.invoice_no) > 12:
        problems.append('invoice no is longer than 12 characters')
    return problems


def check_fleet_ref(rec: FleetInvoice) -> list:
    problems = []
    if not rec.fleet_ref or not rec.fleet_ref.strip():
        problems.append('fleet ref is required')
    elif len(rec.fleet_ref) > 10:
        problems.append('fleet ref is longer than 10 characters')
    return problems


def check_reserve_amount(rec: FleetInvoice) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_sum_insured(rec: FleetInvoice) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_gross_amount(rec: FleetInvoice) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_approved_flag(rec: FleetInvoice) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_country_code(rec: FleetInvoice) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_cargo_class(rec: FleetInvoice) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_deductible_amount(rec: FleetInvoice) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_peril_code(rec: FleetInvoice) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_gross_weight_kg(rec: FleetInvoice) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


