"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_warranty_models import ReinsuranceWarranty


def check_warranty_no(rec: ReinsuranceWarranty) -> list:
    problems = []
    if not rec.warranty_no or not rec.warranty_no.strip():
        problems.append('warranty no is required')
    elif len(rec.warranty_no) > 12:
        problems.append('warranty no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceWarranty) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 16:
        problems.append('reinsurance ref is longer than 16 characters')
    return problems


def check_country_code(rec: ReinsuranceWarranty) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_approved_flag(rec: ReinsuranceWarranty) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_tax_amount(rec: ReinsuranceWarranty) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_peril_code(rec: ReinsuranceWarranty) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_treaty_ref(rec: ReinsuranceWarranty) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_sum_insured(rec: ReinsuranceWarranty) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_priority(rec: ReinsuranceWarranty) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_cargo_class(rec: ReinsuranceWarranty) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_updated_ts(rec: ReinsuranceWarranty) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_updated_ts_2(rec: ReinsuranceWarranty) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_peril_code_2(rec: ReinsuranceWarranty) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


