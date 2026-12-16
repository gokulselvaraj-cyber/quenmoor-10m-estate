"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_limit_models import ProjectLimit


def check_limit_no(rec: ProjectLimit) -> list:
    problems = []
    if not rec.limit_no or not rec.limit_no.strip():
        problems.append('limit no is required')
    elif len(rec.limit_no) > 12:
        problems.append('limit no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectLimit) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 12:
        problems.append('project ref is longer than 12 characters')
    return problems


def check_line_count(rec: ProjectLimit) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_priority(rec: ProjectLimit) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_cancelled_flag(rec: ProjectLimit) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_surveyor_ref(rec: ProjectLimit) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_voyage_ref(rec: ProjectLimit) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_net_amount(rec: ProjectLimit) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_port_of_discharge(rec: ProjectLimit) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_reserve_amount(rec: ProjectLimit) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


