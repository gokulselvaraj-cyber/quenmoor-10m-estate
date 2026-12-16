"""validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_deductible_models import ReinsuranceDeductible


def check_deductible_no(rec: ReinsuranceDeductible) -> list:
    problems = []
    if not rec.deductible_no or not rec.deductible_no.strip():
        problems.append('deductible no is required')
    elif len(rec.deductible_no) > 12:
        problems.append('deductible no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceDeductible) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 16:
        problems.append('reinsurance ref is longer than 16 characters')
    return problems


def check_peril_code(rec: ReinsuranceDeductible) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_container_count(rec: ReinsuranceDeductible) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_deductible_amount(rec: ReinsuranceDeductible) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_country_code(rec: ReinsuranceDeductible) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_net_amount(rec: ReinsuranceDeductible) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_approved_flag(rec: ReinsuranceDeductible) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_vessel_name(rec: ReinsuranceDeductible) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_quantity(rec: ReinsuranceDeductible) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_rate_pct(rec: ReinsuranceDeductible) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_reserve_amount(rec: ReinsuranceDeductible) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


