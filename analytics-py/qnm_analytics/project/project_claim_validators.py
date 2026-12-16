"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_claim_models import ProjectClaim


def check_claim_no(rec: ProjectClaim) -> list:
    problems = []
    if not rec.claim_no or not rec.claim_no.strip():
        problems.append('claim no is required')
    elif len(rec.claim_no) > 12:
        problems.append('claim no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectClaim) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 10:
        problems.append('project ref is longer than 10 characters')
    return problems


def check_broker_ref(rec: ProjectClaim) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_vessel_name(rec: ProjectClaim) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_updated_ts(rec: ProjectClaim) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_effective_date(rec: ProjectClaim) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_gross_weight_kg(rec: ProjectClaim) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_status_code(rec: ProjectClaim) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_created_ts(rec: ProjectClaim) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_cancelled_flag(rec: ProjectClaim) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_sum_insured(rec: ProjectClaim) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_contact_email(rec: ProjectClaim) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_approved_flag(rec: ProjectClaim) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_country_code(rec: ProjectClaim) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


