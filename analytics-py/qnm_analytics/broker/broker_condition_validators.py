"""validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_condition_models import BrokerCondition


def check_condition_no(rec: BrokerCondition) -> list:
    problems = []
    if not rec.condition_no or not rec.condition_no.strip():
        problems.append('condition no is required')
    elif len(rec.condition_no) > 12:
        problems.append('condition no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerCondition) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 12:
        problems.append('broker ref is longer than 12 characters')
    return problems


def check_country_code(rec: BrokerCondition) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_sum_insured(rec: BrokerCondition) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_tax_amount(rec: BrokerCondition) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_reserve_amount(rec: BrokerCondition) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_cancelled_flag(rec: BrokerCondition) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_priority(rec: BrokerCondition) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_updated_ts(rec: BrokerCondition) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_created_by(rec: BrokerCondition) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_lien_flag(rec: BrokerCondition) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_deductible_amount(rec: BrokerCondition) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_rate_pct(rec: BrokerCondition) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_net_amount(rec: BrokerCondition) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def is_broker_condition_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker condition approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_priority_2(rec: BrokerCondition) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


