"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_invoice_models import TransitInvoice


def check_invoice_no(rec: TransitInvoice) -> list:
    problems = []
    if not rec.invoice_no or not rec.invoice_no.strip():
        problems.append('invoice no is required')
    elif len(rec.invoice_no) > 12:
        problems.append('invoice no is longer than 12 characters')
    return problems


def check_transit_ref(rec: TransitInvoice) -> list:
    problems = []
    if not rec.transit_ref or not rec.transit_ref.strip():
        problems.append('transit ref is required')
    elif len(rec.transit_ref) > 12:
        problems.append('transit ref is longer than 12 characters')
    return problems


def check_quantity(rec: TransitInvoice) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_created_ts(rec: TransitInvoice) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_lien_flag(rec: TransitInvoice) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_rate_pct(rec: TransitInvoice) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_sum_insured(rec: TransitInvoice) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_port_of_loading(rec: TransitInvoice) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_vessel_name(rec: TransitInvoice) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_approved_flag(rec: TransitInvoice) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_transit_invoice_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit invoice posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_sum_insured_2(rec: TransitInvoice) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_quantity_2(rec: TransitInvoice) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_transit_ref_2(rec: TransitInvoice) -> list:
    problems = []
    if not rec.transit_ref or not rec.transit_ref.strip():
        problems.append('transit ref is required')
    elif len(rec.transit_ref) > 12:
        problems.append('transit ref is longer than 12 characters')
    return problems


