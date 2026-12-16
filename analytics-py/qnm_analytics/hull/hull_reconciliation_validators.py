"""validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_reconciliation_models import HullReconciliation


def check_reconciliation_no(rec: HullReconciliation) -> list:
    problems = []
    if not rec.reconciliation_no or not rec.reconciliation_no.strip():
        problems.append('reconciliation no is required')
    elif len(rec.reconciliation_no) > 12:
        problems.append('reconciliation no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullReconciliation) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 12:
        problems.append('hull ref is longer than 12 characters')
    return problems


def check_contact_email(rec: HullReconciliation) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_quantity(rec: HullReconciliation) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_peril_code(rec: HullReconciliation) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_lien_flag(rec: HullReconciliation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_tax_amount(rec: HullReconciliation) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_status_code(rec: HullReconciliation) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_insured_name(rec: HullReconciliation) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


