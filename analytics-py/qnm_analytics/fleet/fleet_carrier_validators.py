"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_carrier_models import FleetCarrier


def check_carrier_no(rec: FleetCarrier) -> list:
    problems = []
    if not rec.carrier_no or not rec.carrier_no.strip():
        problems.append('carrier no is required')
    elif len(rec.carrier_no) > 12:
        problems.append('carrier no is longer than 12 characters')
    return problems


def check_fleet_ref(rec: FleetCarrier) -> list:
    problems = []
    if not rec.fleet_ref or not rec.fleet_ref.strip():
        problems.append('fleet ref is required')
    elif len(rec.fleet_ref) > 10:
        problems.append('fleet ref is longer than 10 characters')
    return problems


def check_sum_insured(rec: FleetCarrier) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_contact_email(rec: FleetCarrier) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_cancelled_flag(rec: FleetCarrier) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_insured_name(rec: FleetCarrier) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_approved_flag(rec: FleetCarrier) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_lien_flag(rec: FleetCarrier) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_quantity(rec: FleetCarrier) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_rate_pct(rec: FleetCarrier) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_peril_code(rec: FleetCarrier) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_broker_ref(rec: FleetCarrier) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def is_fleet_carrier_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet carrier posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_fleet_ref_2(rec: FleetCarrier) -> list:
    problems = []
    if not rec.fleet_ref or not rec.fleet_ref.strip():
        problems.append('fleet ref is required')
    elif len(rec.fleet_ref) > 10:
        problems.append('fleet ref is longer than 10 characters')
    return problems


def is_fleet_carrier_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet carrier reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_insured_name_2(rec: FleetCarrier) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_insured_name_3(rec: FleetCarrier) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def is_fleet_carrier_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet carrier loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_carrier_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet carrier approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


