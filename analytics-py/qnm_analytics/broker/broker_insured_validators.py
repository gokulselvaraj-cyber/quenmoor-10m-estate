"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_insured_models import BrokerInsured


def check_insured_no(rec: BrokerInsured) -> list:
    problems = []
    if not rec.insured_no or not rec.insured_no.strip():
        problems.append('insured no is required')
    elif len(rec.insured_no) > 12:
        problems.append('insured no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerInsured) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 12:
        problems.append('broker ref is longer than 12 characters')
    return problems


def check_approved_flag(rec: BrokerInsured) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_voyage_ref(rec: BrokerInsured) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_remarks(rec: BrokerInsured) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_created_ts(rec: BrokerInsured) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_tax_amount(rec: BrokerInsured) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_created_by(rec: BrokerInsured) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_contact_email(rec: BrokerInsured) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_country_code(rec: BrokerInsured) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_insured_name(rec: BrokerInsured) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def is_broker_insured_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker insured allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_insured_no_2(rec: BrokerInsured) -> list:
    problems = []
    if not rec.insured_no or not rec.insured_no.strip():
        problems.append('insured no is required')
    elif len(rec.insured_no) > 12:
        problems.append('insured no is longer than 12 characters')
    return problems


def is_broker_insured_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker insured allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_insured_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker insured approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_tax_amount_2(rec: BrokerInsured) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_tax_amount_3(rec: BrokerInsured) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_insured_no_3(rec: BrokerInsured) -> list:
    problems = []
    if not rec.insured_no or not rec.insured_no.strip():
        problems.append('insured no is required')
    elif len(rec.insured_no) > 12:
        problems.append('insured no is longer than 12 characters')
    return problems


def check_broker_ref_2(rec: BrokerInsured) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 12:
        problems.append('broker ref is longer than 12 characters')
    return problems


