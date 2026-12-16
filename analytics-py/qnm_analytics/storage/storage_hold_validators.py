"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_hold_models import StorageHold


def check_hold_no(rec: StorageHold) -> list:
    problems = []
    if not rec.hold_no or not rec.hold_no.strip():
        problems.append('hold no is required')
    elif len(rec.hold_no) > 12:
        problems.append('hold no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageHold) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 10:
        problems.append('storage ref is longer than 10 characters')
    return problems


def check_net_amount(rec: StorageHold) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_contact_email(rec: StorageHold) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_treaty_ref(rec: StorageHold) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_approved_flag(rec: StorageHold) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_deductible_amount(rec: StorageHold) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_insured_name(rec: StorageHold) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_cancelled_flag(rec: StorageHold) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_currency_code(rec: StorageHold) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_line_count(rec: StorageHold) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


