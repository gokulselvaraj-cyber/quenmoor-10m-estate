"""validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_manifest_models import TransitManifest


def check_manifest_no(rec: TransitManifest) -> list:
    problems = []
    if not rec.manifest_no or not rec.manifest_no.strip():
        problems.append('manifest no is required')
    elif len(rec.manifest_no) > 12:
        problems.append('manifest no is longer than 12 characters')
    return problems


def check_transit_ref(rec: TransitManifest) -> list:
    problems = []
    if not rec.transit_ref or not rec.transit_ref.strip():
        problems.append('transit ref is required')
    elif len(rec.transit_ref) > 10:
        problems.append('transit ref is longer than 10 characters')
    return problems


def check_expiry_date(rec: TransitManifest) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_priority(rec: TransitManifest) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_container_count(rec: TransitManifest) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_deductible_amount(rec: TransitManifest) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_cargo_class(rec: TransitManifest) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_gross_amount(rec: TransitManifest) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_port_of_loading(rec: TransitManifest) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_cancelled_flag(rec: TransitManifest) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_sum_insured(rec: TransitManifest) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_country_code(rec: TransitManifest) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_container_count_2(rec: TransitManifest) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def is_transit_manifest_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit manifest allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_gross_amount_2(rec: TransitManifest) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def is_transit_manifest_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit manifest approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_manifest_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit manifest approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_sum_insured_2(rec: TransitManifest) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_expiry_date_2(rec: TransitManifest) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


