"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_adjuster_models import BrokerAdjuster


def check_adjuster_no(rec: BrokerAdjuster) -> list:
    problems = []
    if not rec.adjuster_no or not rec.adjuster_no.strip():
        problems.append('adjuster no is required')
    elif len(rec.adjuster_no) > 12:
        problems.append('adjuster no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerAdjuster) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 12:
        problems.append('broker ref is longer than 12 characters')
    return problems


def check_created_ts(rec: BrokerAdjuster) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_status_code(rec: BrokerAdjuster) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_lien_flag(rec: BrokerAdjuster) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_amount(rec: BrokerAdjuster) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_deductible_amount(rec: BrokerAdjuster) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_cancelled_flag(rec: BrokerAdjuster) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_peril_code(rec: BrokerAdjuster) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_quantity(rec: BrokerAdjuster) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_surveyor_ref(rec: BrokerAdjuster) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_quantity_2(rec: BrokerAdjuster) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def is_broker_adjuster_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker adjuster posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


