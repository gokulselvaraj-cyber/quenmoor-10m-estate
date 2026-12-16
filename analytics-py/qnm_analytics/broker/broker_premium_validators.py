"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_premium_models import BrokerPremium


def check_premium_no(rec: BrokerPremium) -> list:
    problems = []
    if not rec.premium_no or not rec.premium_no.strip():
        problems.append('premium no is required')
    elif len(rec.premium_no) > 12:
        problems.append('premium no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerPremium) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 10:
        problems.append('broker ref is longer than 10 characters')
    return problems


def check_peril_code(rec: BrokerPremium) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_created_by(rec: BrokerPremium) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_priority(rec: BrokerPremium) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_insured_name(rec: BrokerPremium) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_cargo_class(rec: BrokerPremium) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_sum_insured(rec: BrokerPremium) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_lien_flag(rec: BrokerPremium) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_approved_flag(rec: BrokerPremium) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_net_amount(rec: BrokerPremium) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_settlement_date(rec: BrokerPremium) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_created_ts(rec: BrokerPremium) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def is_broker_premium_within_tolerance_14(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker premium reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


