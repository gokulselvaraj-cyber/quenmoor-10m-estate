"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_reserve_models import ProjectReserve


def check_reserve_no(rec: ProjectReserve) -> list:
    problems = []
    if not rec.reserve_no or not rec.reserve_no.strip():
        problems.append('reserve no is required')
    elif len(rec.reserve_no) > 12:
        problems.append('reserve no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectReserve) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 16:
        problems.append('project ref is longer than 16 characters')
    return problems


def check_container_count(rec: ProjectReserve) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_created_ts(rec: ProjectReserve) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_gross_amount(rec: ProjectReserve) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_quantity(rec: ProjectReserve) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_broker_ref(rec: ProjectReserve) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_voyage_ref(rec: ProjectReserve) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_cancelled_flag(rec: ProjectReserve) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_effective_date(rec: ProjectReserve) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_updated_ts(rec: ProjectReserve) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_status_code(rec: ProjectReserve) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_net_amount(rec: ProjectReserve) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_line_count(rec: ProjectReserve) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_reserve_no_2(rec: ProjectReserve) -> list:
    problems = []
    if not rec.reserve_no or not rec.reserve_no.strip():
        problems.append('reserve no is required')
    elif len(rec.reserve_no) > 12:
        problems.append('reserve no is longer than 12 characters')
    return problems


def check_effective_date_2(rec: ProjectReserve) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_quantity_2(rec: ProjectReserve) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_cancelled_flag_2(rec: ProjectReserve) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_container_count_2(rec: ProjectReserve) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_status_code_2(rec: ProjectReserve) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


