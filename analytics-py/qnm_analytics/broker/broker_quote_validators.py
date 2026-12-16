"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_quote_models import BrokerQuote


def check_quote_no(rec: BrokerQuote) -> list:
    problems = []
    if not rec.quote_no or not rec.quote_no.strip():
        problems.append('quote no is required')
    elif len(rec.quote_no) > 12:
        problems.append('quote no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerQuote) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 12:
        problems.append('broker ref is longer than 12 characters')
    return problems


def check_effective_date(rec: BrokerQuote) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_reserve_amount(rec: BrokerQuote) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_treaty_ref(rec: BrokerQuote) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_gross_amount(rec: BrokerQuote) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_priority(rec: BrokerQuote) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_peril_code(rec: BrokerQuote) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_approved_flag(rec: BrokerQuote) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_net_amount(rec: BrokerQuote) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


