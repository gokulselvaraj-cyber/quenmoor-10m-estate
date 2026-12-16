"""validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_statement_models import ProjectStatement


def check_statement_no(rec: ProjectStatement) -> list:
    problems = []
    if not rec.statement_no or not rec.statement_no.strip():
        problems.append('statement no is required')
    elif len(rec.statement_no) > 12:
        problems.append('statement no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectStatement) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 12:
        problems.append('project ref is longer than 12 characters')
    return problems


def check_line_count(rec: ProjectStatement) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_port_of_loading(rec: ProjectStatement) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_container_count(rec: ProjectStatement) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_status_code(rec: ProjectStatement) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_cargo_class(rec: ProjectStatement) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_expiry_date(rec: ProjectStatement) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_vessel_name(rec: ProjectStatement) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_expiry_date_2(rec: ProjectStatement) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_project_ref_2(rec: ProjectStatement) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 12:
        problems.append('project ref is longer than 12 characters')
    return problems


