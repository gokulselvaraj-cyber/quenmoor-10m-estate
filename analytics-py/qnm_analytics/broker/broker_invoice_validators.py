"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_invoice_models import BrokerInvoice


def check_invoice_no(rec: BrokerInvoice) -> list:
    problems = []
    if not rec.invoice_no or not rec.invoice_no.strip():
        problems.append('invoice no is required')
    elif len(rec.invoice_no) > 12:
        problems.append('invoice no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerInvoice) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 16:
        problems.append('broker ref is longer than 16 characters')
    return problems


def check_updated_ts(rec: BrokerInvoice) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_effective_date(rec: BrokerInvoice) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_priority(rec: BrokerInvoice) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_currency_code(rec: BrokerInvoice) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_gross_amount(rec: BrokerInvoice) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_lien_flag(rec: BrokerInvoice) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_country_code(rec: BrokerInvoice) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_approved_flag(rec: BrokerInvoice) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_line_count(rec: BrokerInvoice) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_line_count_2(rec: BrokerInvoice) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def is_broker_invoice_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker invoice enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


