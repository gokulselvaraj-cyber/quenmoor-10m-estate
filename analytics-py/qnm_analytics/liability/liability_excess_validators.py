"""validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_excess_models import LiabilityExcess


def check_excess_no(rec: LiabilityExcess) -> list:
    problems = []
    if not rec.excess_no or not rec.excess_no.strip():
        problems.append('excess no is required')
    elif len(rec.excess_no) > 12:
        problems.append('excess no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityExcess) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 10:
        problems.append('liability ref is longer than 10 characters')
    return problems


def check_voyage_ref(rec: LiabilityExcess) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_surveyor_ref(rec: LiabilityExcess) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_status_code(rec: LiabilityExcess) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_quantity(rec: LiabilityExcess) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_created_ts(rec: LiabilityExcess) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_gross_weight_kg(rec: LiabilityExcess) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_priority(rec: LiabilityExcess) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_lien_flag(rec: LiabilityExcess) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_deductible_amount(rec: LiabilityExcess) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_broker_ref(rec: LiabilityExcess) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_insured_name(rec: LiabilityExcess) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_updated_ts(rec: LiabilityExcess) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_lien_flag_2(rec: LiabilityExcess) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_liability_ref_2(rec: LiabilityExcess) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 10:
        problems.append('liability ref is longer than 10 characters')
    return problems


def check_broker_ref_2(rec: LiabilityExcess) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def is_liability_excess_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability excess screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


