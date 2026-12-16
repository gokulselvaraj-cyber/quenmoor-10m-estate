"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_invoice_models import HullInvoice


def check_invoice_no(rec: HullInvoice) -> list:
    problems = []
    if not rec.invoice_no or not rec.invoice_no.strip():
        problems.append('invoice no is required')
    elif len(rec.invoice_no) > 12:
        problems.append('invoice no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullInvoice) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 10:
        problems.append('hull ref is longer than 10 characters')
    return problems


def check_approved_flag(rec: HullInvoice) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_net_amount(rec: HullInvoice) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_port_of_discharge(rec: HullInvoice) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_expiry_date(rec: HullInvoice) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_gross_weight_kg(rec: HullInvoice) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_currency_code(rec: HullInvoice) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_tax_amount(rec: HullInvoice) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_updated_ts(rec: HullInvoice) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


