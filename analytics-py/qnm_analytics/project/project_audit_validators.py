"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_audit_models import ProjectAudit


def check_audit_no(rec: ProjectAudit) -> list:
    problems = []
    if not rec.audit_no or not rec.audit_no.strip():
        problems.append('audit no is required')
    elif len(rec.audit_no) > 12:
        problems.append('audit no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectAudit) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 16:
        problems.append('project ref is longer than 16 characters')
    return problems


def check_updated_ts(rec: ProjectAudit) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_gross_amount(rec: ProjectAudit) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_expiry_date(rec: ProjectAudit) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_created_ts(rec: ProjectAudit) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_approved_flag(rec: ProjectAudit) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_settlement_date(rec: ProjectAudit) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_port_of_discharge(rec: ProjectAudit) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_lien_flag(rec: ProjectAudit) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_treaty_ref(rec: ProjectAudit) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_peril_code(rec: ProjectAudit) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_contact_email(rec: ProjectAudit) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


