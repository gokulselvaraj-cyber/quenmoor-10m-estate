"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_salvage_models import StorageSalvage


def check_salvage_no(rec: StorageSalvage) -> list:
    problems = []
    if not rec.salvage_no or not rec.salvage_no.strip():
        problems.append('salvage no is required')
    elif len(rec.salvage_no) > 12:
        problems.append('salvage no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageSalvage) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 16:
        problems.append('storage ref is longer than 16 characters')
    return problems


def check_cargo_class(rec: StorageSalvage) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_deductible_amount(rec: StorageSalvage) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_currency_code(rec: StorageSalvage) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_surveyor_ref(rec: StorageSalvage) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_updated_ts(rec: StorageSalvage) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_contact_email(rec: StorageSalvage) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_effective_date(rec: StorageSalvage) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


