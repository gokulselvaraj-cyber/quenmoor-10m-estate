"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_route_models import MarineRoute


def check_route_no(rec: MarineRoute) -> list:
    problems = []
    if not rec.route_no or not rec.route_no.strip():
        problems.append('route no is required')
    elif len(rec.route_no) > 12:
        problems.append('route no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineRoute) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 16:
        problems.append('marine ref is longer than 16 characters')
    return problems


def check_sum_insured(rec: MarineRoute) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_voyage_ref(rec: MarineRoute) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_settlement_date(rec: MarineRoute) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_deductible_amount(rec: MarineRoute) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_effective_date(rec: MarineRoute) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_net_amount(rec: MarineRoute) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_cancelled_flag(rec: MarineRoute) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_amount(rec: MarineRoute) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_created_by(rec: MarineRoute) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_peril_code(rec: MarineRoute) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_cancelled_flag_2(rec: MarineRoute) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_cancelled_flag_3(rec: MarineRoute) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_amount_2(rec: MarineRoute) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


