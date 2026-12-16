"""validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_commission_models import StorageCommission


def check_commission_no(rec: StorageCommission) -> list:
    problems = []
    if not rec.commission_no or not rec.commission_no.strip():
        problems.append('commission no is required')
    elif len(rec.commission_no) > 12:
        problems.append('commission no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageCommission) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 16:
        problems.append('storage ref is longer than 16 characters')
    return problems


def check_created_ts(rec: StorageCommission) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_status_code(rec: StorageCommission) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_quantity(rec: StorageCommission) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_vessel_name(rec: StorageCommission) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_port_of_loading(rec: StorageCommission) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_gross_amount(rec: StorageCommission) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_broker_ref(rec: StorageCommission) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_container_count(rec: StorageCommission) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def is_storage_commission_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage commission extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_commission_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage commission loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_commission_no_2(rec: StorageCommission) -> list:
    problems = []
    if not rec.commission_no or not rec.commission_no.strip():
        problems.append('commission no is required')
    elif len(rec.commission_no) > 12:
        problems.append('commission no is longer than 12 characters')
    return problems


