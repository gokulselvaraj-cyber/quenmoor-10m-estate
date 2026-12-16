"""validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_condition_models import StorageCondition


def check_condition_no(rec: StorageCondition) -> list:
    problems = []
    if not rec.condition_no or not rec.condition_no.strip():
        problems.append('condition no is required')
    elif len(rec.condition_no) > 12:
        problems.append('condition no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageCondition) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 10:
        problems.append('storage ref is longer than 10 characters')
    return problems


def check_lien_flag(rec: StorageCondition) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_expiry_date(rec: StorageCondition) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_voyage_ref(rec: StorageCondition) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_vessel_name(rec: StorageCondition) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_updated_ts(rec: StorageCondition) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_deductible_amount(rec: StorageCondition) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_peril_code(rec: StorageCondition) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_cargo_class(rec: StorageCondition) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_sum_insured(rec: StorageCondition) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_quantity(rec: StorageCondition) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_treaty_ref(rec: StorageCondition) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


