"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_slip_models import StorageSlip


def check_slip_no(rec: StorageSlip) -> list:
    problems = []
    if not rec.slip_no or not rec.slip_no.strip():
        problems.append('slip no is required')
    elif len(rec.slip_no) > 12:
        problems.append('slip no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageSlip) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 12:
        problems.append('storage ref is longer than 12 characters')
    return problems


def check_reserve_amount(rec: StorageSlip) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_updated_ts(rec: StorageSlip) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_lien_flag(rec: StorageSlip) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_weight_kg(rec: StorageSlip) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_created_by(rec: StorageSlip) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_gross_amount(rec: StorageSlip) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_settlement_date(rec: StorageSlip) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_status_code(rec: StorageSlip) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


