"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_inspection_models import BrokerInspection


def check_inspection_no(rec: BrokerInspection) -> list:
    problems = []
    if not rec.inspection_no or not rec.inspection_no.strip():
        problems.append('inspection no is required')
    elif len(rec.inspection_no) > 12:
        problems.append('inspection no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerInspection) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 12:
        problems.append('broker ref is longer than 12 characters')
    return problems


def check_insured_name(rec: BrokerInspection) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_quantity(rec: BrokerInspection) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_cancelled_flag(rec: BrokerInspection) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_created_ts(rec: BrokerInspection) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_country_code(rec: BrokerInspection) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_container_count(rec: BrokerInspection) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_sum_insured(rec: BrokerInspection) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_tax_amount(rec: BrokerInspection) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_reserve_amount(rec: BrokerInspection) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def is_broker_inspection_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker inspection flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_sum_insured_2(rec: BrokerInspection) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def is_broker_inspection_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker inspection reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_inspection_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker inspection archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_inspection_within_limit_13(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker inspection screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_inspection_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker inspection recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


