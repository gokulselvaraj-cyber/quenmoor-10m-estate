"""validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_reconciliation_models import MarineReconciliation


def check_reconciliation_no(rec: MarineReconciliation) -> list:
    problems = []
    if not rec.reconciliation_no or not rec.reconciliation_no.strip():
        problems.append('reconciliation no is required')
    elif len(rec.reconciliation_no) > 12:
        problems.append('reconciliation no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineReconciliation) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 12:
        problems.append('marine ref is longer than 12 characters')
    return problems


def check_line_count(rec: MarineReconciliation) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_voyage_ref(rec: MarineReconciliation) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_effective_date(rec: MarineReconciliation) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_expiry_date(rec: MarineReconciliation) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_created_ts(rec: MarineReconciliation) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_reserve_amount(rec: MarineReconciliation) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_cancelled_flag(rec: MarineReconciliation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_vessel_name(rec: MarineReconciliation) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_sum_insured(rec: MarineReconciliation) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_sum_insured_2(rec: MarineReconciliation) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_marine_ref_2(rec: MarineReconciliation) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 12:
        problems.append('marine ref is longer than 12 characters')
    return problems


def check_expiry_date_2(rec: MarineReconciliation) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_expiry_date_3(rec: MarineReconciliation) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_voyage_ref_2(rec: MarineReconciliation) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_sum_insured_3(rec: MarineReconciliation) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def is_marine_reconciliation_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine reconciliation re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


