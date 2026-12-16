"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_depot_models import StorageDepot


def check_depot_no(rec: StorageDepot) -> list:
    problems = []
    if not rec.depot_no or not rec.depot_no.strip():
        problems.append('depot no is required')
    elif len(rec.depot_no) > 12:
        problems.append('depot no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageDepot) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 12:
        problems.append('storage ref is longer than 12 characters')
    return problems


def check_surveyor_ref(rec: StorageDepot) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_approved_flag(rec: StorageDepot) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_voyage_ref(rec: StorageDepot) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_rate_pct(rec: StorageDepot) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_tax_amount(rec: StorageDepot) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_status_code(rec: StorageDepot) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_cancelled_flag(rec: StorageDepot) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_expiry_date(rec: StorageDepot) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_broker_ref(rec: StorageDepot) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_updated_ts(rec: StorageDepot) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_vessel_name(rec: StorageDepot) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


