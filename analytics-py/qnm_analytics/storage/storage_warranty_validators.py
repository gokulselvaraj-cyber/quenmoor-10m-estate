"""validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_warranty_models import StorageWarranty


def check_warranty_no(rec: StorageWarranty) -> list:
    problems = []
    if not rec.warranty_no or not rec.warranty_no.strip():
        problems.append('warranty no is required')
    elif len(rec.warranty_no) > 12:
        problems.append('warranty no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageWarranty) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 10:
        problems.append('storage ref is longer than 10 characters')
    return problems


def check_effective_date(rec: StorageWarranty) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_surveyor_ref(rec: StorageWarranty) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_gross_weight_kg(rec: StorageWarranty) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_created_ts(rec: StorageWarranty) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_lien_flag(rec: StorageWarranty) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_tax_amount(rec: StorageWarranty) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_deductible_amount(rec: StorageWarranty) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_created_by(rec: StorageWarranty) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_port_of_discharge(rec: StorageWarranty) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_reserve_amount(rec: StorageWarranty) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_voyage_ref(rec: StorageWarranty) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_peril_code(rec: StorageWarranty) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_lien_flag_2(rec: StorageWarranty) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_warranty_no_2(rec: StorageWarranty) -> list:
    problems = []
    if not rec.warranty_no or not rec.warranty_no.strip():
        problems.append('warranty no is required')
    elif len(rec.warranty_no) > 12:
        problems.append('warranty no is longer than 12 characters')
    return problems


def check_effective_date_2(rec: StorageWarranty) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_deductible_amount_2(rec: StorageWarranty) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_deductible_amount_3(rec: StorageWarranty) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


