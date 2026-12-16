"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_bordereau_models import StorageBordereau


def check_bordereau_no(rec: StorageBordereau) -> list:
    problems = []
    if not rec.bordereau_no or not rec.bordereau_no.strip():
        problems.append('bordereau no is required')
    elif len(rec.bordereau_no) > 12:
        problems.append('bordereau no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageBordereau) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 16:
        problems.append('storage ref is longer than 16 characters')
    return problems


def check_vessel_name(rec: StorageBordereau) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_line_count(rec: StorageBordereau) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_port_of_discharge(rec: StorageBordereau) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_voyage_ref(rec: StorageBordereau) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_gross_weight_kg(rec: StorageBordereau) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_insured_name(rec: StorageBordereau) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_container_count(rec: StorageBordereau) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_rate_pct(rec: StorageBordereau) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_remarks(rec: StorageBordereau) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def is_storage_bordereau_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage bordereau archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_insured_name_2(rec: StorageBordereau) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_line_count_2(rec: StorageBordereau) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def is_storage_bordereau_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage bordereau screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_bordereau_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage bordereau enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_insured_name_3(rec: StorageBordereau) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_bordereau_no_2(rec: StorageBordereau) -> list:
    problems = []
    if not rec.bordereau_no or not rec.bordereau_no.strip():
        problems.append('bordereau no is required')
    elif len(rec.bordereau_no) > 12:
        problems.append('bordereau no is longer than 12 characters')
    return problems


def check_line_count_3(rec: StorageBordereau) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


