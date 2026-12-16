"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_commission_models import OffshoreCommission


def check_commission_no(rec: OffshoreCommission) -> list:
    problems = []
    if not rec.commission_no or not rec.commission_no.strip():
        problems.append('commission no is required')
    elif len(rec.commission_no) > 12:
        problems.append('commission no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreCommission) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 10:
        problems.append('offshore ref is longer than 10 characters')
    return problems


def check_deductible_amount(rec: OffshoreCommission) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_created_ts(rec: OffshoreCommission) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_updated_ts(rec: OffshoreCommission) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_treaty_ref(rec: OffshoreCommission) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_cancelled_flag(rec: OffshoreCommission) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_surveyor_ref(rec: OffshoreCommission) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_line_count(rec: OffshoreCommission) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


