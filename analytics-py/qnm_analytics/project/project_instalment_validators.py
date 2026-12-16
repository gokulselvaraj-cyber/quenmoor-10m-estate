"""validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_instalment_models import ProjectInstalment


def check_instalment_no(rec: ProjectInstalment) -> list:
    problems = []
    if not rec.instalment_no or not rec.instalment_no.strip():
        problems.append('instalment no is required')
    elif len(rec.instalment_no) > 12:
        problems.append('instalment no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectInstalment) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 16:
        problems.append('project ref is longer than 16 characters')
    return problems


def check_expiry_date(rec: ProjectInstalment) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_treaty_ref(rec: ProjectInstalment) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_country_code(rec: ProjectInstalment) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_surveyor_ref(rec: ProjectInstalment) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_port_of_discharge(rec: ProjectInstalment) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_created_by(rec: ProjectInstalment) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_settlement_date(rec: ProjectInstalment) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def is_project_instalment_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project instalment archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


