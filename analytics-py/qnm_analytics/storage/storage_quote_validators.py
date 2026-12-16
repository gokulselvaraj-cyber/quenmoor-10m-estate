"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_quote_models import StorageQuote


def check_quote_no(rec: StorageQuote) -> list:
    problems = []
    if not rec.quote_no or not rec.quote_no.strip():
        problems.append('quote no is required')
    elif len(rec.quote_no) > 12:
        problems.append('quote no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageQuote) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 10:
        problems.append('storage ref is longer than 10 characters')
    return problems


def check_created_ts(rec: StorageQuote) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_surveyor_ref(rec: StorageQuote) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_approved_flag(rec: StorageQuote) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_broker_ref(rec: StorageQuote) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_created_by(rec: StorageQuote) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_deductible_amount(rec: StorageQuote) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_lien_flag(rec: StorageQuote) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_storage_quote_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage quote reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_approved_flag_2(rec: StorageQuote) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_quote_no_2(rec: StorageQuote) -> list:
    problems = []
    if not rec.quote_no or not rec.quote_no.strip():
        problems.append('quote no is required')
    elif len(rec.quote_no) > 12:
        problems.append('quote no is longer than 12 characters')
    return problems


def check_created_ts_2(rec: StorageQuote) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_created_by_2(rec: StorageQuote) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def is_storage_quote_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage quote enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_quote_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage quote flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_quote_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage quote screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_quote_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage quote screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_quote_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage quote posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_quote_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage quote posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_quote_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage quote extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


