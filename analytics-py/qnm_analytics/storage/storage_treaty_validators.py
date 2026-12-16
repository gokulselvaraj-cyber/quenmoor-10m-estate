"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_treaty_models import StorageTreaty


def check_treaty_no(rec: StorageTreaty) -> list:
    problems = []
    if not rec.treaty_no or not rec.treaty_no.strip():
        problems.append('treaty no is required')
    elif len(rec.treaty_no) > 12:
        problems.append('treaty no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageTreaty) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 12:
        problems.append('storage ref is longer than 12 characters')
    return problems


def check_insured_name(rec: StorageTreaty) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_priority(rec: StorageTreaty) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_approved_flag(rec: StorageTreaty) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_treaty_ref(rec: StorageTreaty) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_tax_amount(rec: StorageTreaty) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_updated_ts(rec: StorageTreaty) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_vessel_name(rec: StorageTreaty) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_vessel_name_2(rec: StorageTreaty) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_storage_ref_2(rec: StorageTreaty) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 12:
        problems.append('storage ref is longer than 12 characters')
    return problems


def check_approved_flag_2(rec: StorageTreaty) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_approved_flag_3(rec: StorageTreaty) -> list:
    problems = []
    pass  # flags are always valid
    return problems


