"""validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_referral_models import CargoReferral


def check_referral_no(rec: CargoReferral) -> list:
    problems = []
    if not rec.referral_no or not rec.referral_no.strip():
        problems.append('referral no is required')
    elif len(rec.referral_no) > 12:
        problems.append('referral no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoReferral) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 16:
        problems.append('cargo ref is longer than 16 characters')
    return problems


def check_priority(rec: CargoReferral) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_remarks(rec: CargoReferral) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_updated_ts(rec: CargoReferral) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_insured_name(rec: CargoReferral) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_approved_flag(rec: CargoReferral) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_lien_flag(rec: CargoReferral) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_status_code(rec: CargoReferral) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_sum_insured(rec: CargoReferral) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_broker_ref(rec: CargoReferral) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_rate_pct(rec: CargoReferral) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_approved_flag_2(rec: CargoReferral) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_cargo_referral_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo referral extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_status_code_2(rec: CargoReferral) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_lien_flag_2(rec: CargoReferral) -> list:
    problems = []
    pass  # flags are always valid
    return problems


