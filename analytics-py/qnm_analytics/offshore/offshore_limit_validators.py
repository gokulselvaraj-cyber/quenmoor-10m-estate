"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_limit_models import OffshoreLimit


def check_limit_no(rec: OffshoreLimit) -> list:
    problems = []
    if not rec.limit_no or not rec.limit_no.strip():
        problems.append('limit no is required')
    elif len(rec.limit_no) > 12:
        problems.append('limit no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreLimit) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 12:
        problems.append('offshore ref is longer than 12 characters')
    return problems


def check_effective_date(rec: OffshoreLimit) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_country_code(rec: OffshoreLimit) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_approved_flag(rec: OffshoreLimit) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_reserve_amount(rec: OffshoreLimit) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_updated_ts(rec: OffshoreLimit) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_contact_email(rec: OffshoreLimit) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_peril_code(rec: OffshoreLimit) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_settlement_date(rec: OffshoreLimit) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_limit_no_2(rec: OffshoreLimit) -> list:
    problems = []
    if not rec.limit_no or not rec.limit_no.strip():
        problems.append('limit no is required')
    elif len(rec.limit_no) > 12:
        problems.append('limit no is longer than 12 characters')
    return problems


