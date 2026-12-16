"""validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_exposure_models import HullExposure


def check_exposure_no(rec: HullExposure) -> list:
    problems = []
    if not rec.exposure_no or not rec.exposure_no.strip():
        problems.append('exposure no is required')
    elif len(rec.exposure_no) > 12:
        problems.append('exposure no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullExposure) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 10:
        problems.append('hull ref is longer than 10 characters')
    return problems


def check_gross_amount(rec: HullExposure) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_line_count(rec: HullExposure) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_vessel_name(rec: HullExposure) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_created_by(rec: HullExposure) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_country_code(rec: HullExposure) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_gross_weight_kg(rec: HullExposure) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_status_code(rec: HullExposure) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_remarks(rec: HullExposure) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_reserve_amount(rec: HullExposure) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_gross_weight_kg_2(rec: HullExposure) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def is_hull_exposure_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull exposure archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


