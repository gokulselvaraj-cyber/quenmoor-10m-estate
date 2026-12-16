"""validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_policy_models import ReinsurancePolicy


def check_policy_no(rec: ReinsurancePolicy) -> list:
    problems = []
    if not rec.policy_no or not rec.policy_no.strip():
        problems.append('policy no is required')
    elif len(rec.policy_no) > 12:
        problems.append('policy no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsurancePolicy) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 16:
        problems.append('reinsurance ref is longer than 16 characters')
    return problems


def check_settlement_date(rec: ReinsurancePolicy) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_approved_flag(rec: ReinsurancePolicy) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_surveyor_ref(rec: ReinsurancePolicy) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_treaty_ref(rec: ReinsurancePolicy) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_gross_weight_kg(rec: ReinsurancePolicy) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_lien_flag(rec: ReinsurancePolicy) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_quantity(rec: ReinsurancePolicy) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_reserve_amount(rec: ReinsurancePolicy) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_created_by(rec: ReinsurancePolicy) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_effective_date(rec: ReinsurancePolicy) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_surveyor_ref_2(rec: ReinsurancePolicy) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_approved_flag_2(rec: ReinsurancePolicy) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_reinsurance_ref_2(rec: ReinsurancePolicy) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 16:
        problems.append('reinsurance ref is longer than 16 characters')
    return problems


def check_lien_flag_2(rec: ReinsurancePolicy) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_reinsurance_policy_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance policy screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_settlement_date_2(rec: ReinsurancePolicy) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_reserve_amount_2(rec: ReinsurancePolicy) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_surveyor_ref_3(rec: ReinsurancePolicy) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


