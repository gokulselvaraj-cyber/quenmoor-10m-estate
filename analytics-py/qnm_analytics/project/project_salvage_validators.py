"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_salvage_models import ProjectSalvage


def check_salvage_no(rec: ProjectSalvage) -> list:
    problems = []
    if not rec.salvage_no or not rec.salvage_no.strip():
        problems.append('salvage no is required')
    elif len(rec.salvage_no) > 12:
        problems.append('salvage no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectSalvage) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 16:
        problems.append('project ref is longer than 16 characters')
    return problems


def check_sum_insured(rec: ProjectSalvage) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_remarks(rec: ProjectSalvage) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_approved_flag(rec: ProjectSalvage) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_settlement_date(rec: ProjectSalvage) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_treaty_ref(rec: ProjectSalvage) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_surveyor_ref(rec: ProjectSalvage) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_status_code(rec: ProjectSalvage) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_contact_email(rec: ProjectSalvage) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


