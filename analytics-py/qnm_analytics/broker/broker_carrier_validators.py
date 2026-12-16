"""validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_carrier_models import BrokerCarrier


def check_carrier_no(rec: BrokerCarrier) -> list:
    problems = []
    if not rec.carrier_no or not rec.carrier_no.strip():
        problems.append('carrier no is required')
    elif len(rec.carrier_no) > 12:
        problems.append('carrier no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerCarrier) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 12:
        problems.append('broker ref is longer than 12 characters')
    return problems


def check_contact_email(rec: BrokerCarrier) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_effective_date(rec: BrokerCarrier) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_deductible_amount(rec: BrokerCarrier) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_port_of_loading(rec: BrokerCarrier) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_cancelled_flag(rec: BrokerCarrier) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_created_by(rec: BrokerCarrier) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_created_ts(rec: BrokerCarrier) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_vessel_name(rec: BrokerCarrier) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_updated_ts(rec: BrokerCarrier) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_approved_flag(rec: BrokerCarrier) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_broker_carrier_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker carrier archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_carrier_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker carrier reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_carrier_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker carrier approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_created_ts_2(rec: BrokerCarrier) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


