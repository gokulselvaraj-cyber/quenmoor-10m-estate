"""validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_lineslip_models import TransitLineslip


def check_lineslip_no(rec: TransitLineslip) -> list:
    problems = []
    if not rec.lineslip_no or not rec.lineslip_no.strip():
        problems.append('lineslip no is required')
    elif len(rec.lineslip_no) > 12:
        problems.append('lineslip no is longer than 12 characters')
    return problems


def check_transit_ref(rec: TransitLineslip) -> list:
    problems = []
    if not rec.transit_ref or not rec.transit_ref.strip():
        problems.append('transit ref is required')
    elif len(rec.transit_ref) > 12:
        problems.append('transit ref is longer than 12 characters')
    return problems


def check_settlement_date(rec: TransitLineslip) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_effective_date(rec: TransitLineslip) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_rate_pct(rec: TransitLineslip) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_cargo_class(rec: TransitLineslip) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_port_of_loading(rec: TransitLineslip) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_currency_code(rec: TransitLineslip) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_priority(rec: TransitLineslip) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_created_ts(rec: TransitLineslip) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_priority_2(rec: TransitLineslip) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def is_transit_lineslip_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit lineslip reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_lineslip_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit lineslip recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_port_of_loading_2(rec: TransitLineslip) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


