"""validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_incident_models import StorageIncident


def check_incident_no(rec: StorageIncident) -> list:
    problems = []
    if not rec.incident_no or not rec.incident_no.strip():
        problems.append('incident no is required')
    elif len(rec.incident_no) > 12:
        problems.append('incident no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageIncident) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 16:
        problems.append('storage ref is longer than 16 characters')
    return problems


def check_insured_name(rec: StorageIncident) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_tax_amount(rec: StorageIncident) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_approved_flag(rec: StorageIncident) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_created_by(rec: StorageIncident) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_rate_pct(rec: StorageIncident) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_quantity(rec: StorageIncident) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_peril_code(rec: StorageIncident) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_treaty_ref(rec: StorageIncident) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_status_code(rec: StorageIncident) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_created_ts(rec: StorageIncident) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_deductible_amount(rec: StorageIncident) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_approved_flag_2(rec: StorageIncident) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_storage_incident_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage incident archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_incident_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage incident flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_created_ts_2(rec: StorageIncident) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_treaty_ref_2(rec: StorageIncident) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def is_storage_incident_within_appetite_13(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage incident recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_approved_flag_3(rec: StorageIncident) -> list:
    problems = []
    pass  # flags are always valid
    return problems


