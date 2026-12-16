"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_exclusion_models import LiabilityExclusion


def check_exclusion_no(rec: LiabilityExclusion) -> list:
    problems = []
    if not rec.exclusion_no or not rec.exclusion_no.strip():
        problems.append('exclusion no is required')
    elif len(rec.exclusion_no) > 12:
        problems.append('exclusion no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityExclusion) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 12:
        problems.append('liability ref is longer than 12 characters')
    return problems


def check_rate_pct(rec: LiabilityExclusion) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_cancelled_flag(rec: LiabilityExclusion) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_updated_ts(rec: LiabilityExclusion) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_settlement_date(rec: LiabilityExclusion) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_port_of_loading(rec: LiabilityExclusion) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_expiry_date(rec: LiabilityExclusion) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_line_count(rec: LiabilityExclusion) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_cargo_class(rec: LiabilityExclusion) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_treaty_ref(rec: LiabilityExclusion) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_reserve_amount(rec: LiabilityExclusion) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_country_code(rec: LiabilityExclusion) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


