"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_policy_models import StoragePolicy


def check_policy_no(rec: StoragePolicy) -> list:
    problems = []
    if not rec.policy_no or not rec.policy_no.strip():
        problems.append('policy no is required')
    elif len(rec.policy_no) > 12:
        problems.append('policy no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StoragePolicy) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 16:
        problems.append('storage ref is longer than 16 characters')
    return problems


def check_settlement_date(rec: StoragePolicy) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_vessel_name(rec: StoragePolicy) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_status_code(rec: StoragePolicy) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_approved_flag(rec: StoragePolicy) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_contact_email(rec: StoragePolicy) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_lien_flag(rec: StoragePolicy) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_insured_name(rec: StoragePolicy) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


