"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_reconciliation_models import InlandReconciliation


def check_reconciliation_no(rec: InlandReconciliation) -> list:
    problems = []
    if not rec.reconciliation_no or not rec.reconciliation_no.strip():
        problems.append('reconciliation no is required')
    elif len(rec.reconciliation_no) > 12:
        problems.append('reconciliation no is longer than 12 characters')
    return problems


def check_inland_ref(rec: InlandReconciliation) -> list:
    problems = []
    if not rec.inland_ref or not rec.inland_ref.strip():
        problems.append('inland ref is required')
    elif len(rec.inland_ref) > 16:
        problems.append('inland ref is longer than 16 characters')
    return problems


def check_reserve_amount(rec: InlandReconciliation) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_contact_email(rec: InlandReconciliation) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_status_code(rec: InlandReconciliation) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_net_amount(rec: InlandReconciliation) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_line_count(rec: InlandReconciliation) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_broker_ref(rec: InlandReconciliation) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_insured_name(rec: InlandReconciliation) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_expiry_date(rec: InlandReconciliation) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_gross_amount(rec: InlandReconciliation) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_effective_date(rec: InlandReconciliation) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_lien_flag(rec: InlandReconciliation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_lien_flag_2(rec: InlandReconciliation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_inland_reconciliation_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland reconciliation extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_reconciliation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland reconciliation reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_contact_email_2(rec: InlandReconciliation) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def is_inland_reconciliation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland reconciliation screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


