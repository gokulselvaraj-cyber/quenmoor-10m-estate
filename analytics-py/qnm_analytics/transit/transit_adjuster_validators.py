"""validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_adjuster_models import TransitAdjuster


def check_adjuster_no(rec: TransitAdjuster) -> list:
    problems = []
    if not rec.adjuster_no or not rec.adjuster_no.strip():
        problems.append('adjuster no is required')
    elif len(rec.adjuster_no) > 12:
        problems.append('adjuster no is longer than 12 characters')
    return problems


def check_transit_ref(rec: TransitAdjuster) -> list:
    problems = []
    if not rec.transit_ref or not rec.transit_ref.strip():
        problems.append('transit ref is required')
    elif len(rec.transit_ref) > 16:
        problems.append('transit ref is longer than 16 characters')
    return problems


def check_reserve_amount(rec: TransitAdjuster) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_surveyor_ref(rec: TransitAdjuster) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_cargo_class(rec: TransitAdjuster) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_updated_ts(rec: TransitAdjuster) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_deductible_amount(rec: TransitAdjuster) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_lien_flag(rec: TransitAdjuster) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_amount(rec: TransitAdjuster) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_expiry_date(rec: TransitAdjuster) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


