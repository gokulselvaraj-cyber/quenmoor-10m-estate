"""validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_policy_models import TransitPolicy


def check_policy_no(rec: TransitPolicy) -> list:
    problems = []
    if not rec.policy_no or not rec.policy_no.strip():
        problems.append('policy no is required')
    elif len(rec.policy_no) > 12:
        problems.append('policy no is longer than 12 characters')
    return problems


def check_transit_ref(rec: TransitPolicy) -> list:
    problems = []
    if not rec.transit_ref or not rec.transit_ref.strip():
        problems.append('transit ref is required')
    elif len(rec.transit_ref) > 10:
        problems.append('transit ref is longer than 10 characters')
    return problems


def check_surveyor_ref(rec: TransitPolicy) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_country_code(rec: TransitPolicy) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_rate_pct(rec: TransitPolicy) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_port_of_loading(rec: TransitPolicy) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_tax_amount(rec: TransitPolicy) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_created_by(rec: TransitPolicy) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_net_amount(rec: TransitPolicy) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_deductible_amount(rec: TransitPolicy) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_vessel_name(rec: TransitPolicy) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_voyage_ref(rec: TransitPolicy) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_status_code(rec: TransitPolicy) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def is_transit_policy_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit policy reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_created_by_2(rec: TransitPolicy) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def is_transit_policy_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit policy extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_policy_no_2(rec: TransitPolicy) -> list:
    problems = []
    if not rec.policy_no or not rec.policy_no.strip():
        problems.append('policy no is required')
    elif len(rec.policy_no) > 12:
        problems.append('policy no is longer than 12 characters')
    return problems


