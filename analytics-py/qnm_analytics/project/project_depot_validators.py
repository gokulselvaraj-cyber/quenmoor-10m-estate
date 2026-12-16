"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_depot_models import ProjectDepot


def check_depot_no(rec: ProjectDepot) -> list:
    problems = []
    if not rec.depot_no or not rec.depot_no.strip():
        problems.append('depot no is required')
    elif len(rec.depot_no) > 12:
        problems.append('depot no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectDepot) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 16:
        problems.append('project ref is longer than 16 characters')
    return problems


def check_approved_flag(rec: ProjectDepot) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_net_amount(rec: ProjectDepot) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_reserve_amount(rec: ProjectDepot) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_peril_code(rec: ProjectDepot) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_voyage_ref(rec: ProjectDepot) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_gross_amount(rec: ProjectDepot) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_updated_ts(rec: ProjectDepot) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def is_project_depot_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project depot re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_approved_flag_2(rec: ProjectDepot) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_peril_code_2(rec: ProjectDepot) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_reserve_amount_2(rec: ProjectDepot) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_gross_amount_2(rec: ProjectDepot) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_depot_no_2(rec: ProjectDepot) -> list:
    problems = []
    if not rec.depot_no or not rec.depot_no.strip():
        problems.append('depot no is required')
    elif len(rec.depot_no) > 12:
        problems.append('depot no is longer than 12 characters')
    return problems


