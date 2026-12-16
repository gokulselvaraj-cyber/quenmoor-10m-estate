"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_invoice_models import CargoInvoice


def check_invoice_no(rec: CargoInvoice) -> list:
    problems = []
    if not rec.invoice_no or not rec.invoice_no.strip():
        problems.append('invoice no is required')
    elif len(rec.invoice_no) > 12:
        problems.append('invoice no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoInvoice) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 10:
        problems.append('cargo ref is longer than 10 characters')
    return problems


def check_reserve_amount(rec: CargoInvoice) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_priority(rec: CargoInvoice) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_lien_flag(rec: CargoInvoice) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_voyage_ref(rec: CargoInvoice) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_approved_flag(rec: CargoInvoice) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_created_ts(rec: CargoInvoice) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_peril_code(rec: CargoInvoice) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_insured_name(rec: CargoInvoice) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_tax_amount(rec: CargoInvoice) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_quantity(rec: CargoInvoice) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_currency_code(rec: CargoInvoice) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_container_count(rec: CargoInvoice) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


