"""validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_endorsement_models import StorageEndorsement


def check_endorsement_no(rec: StorageEndorsement) -> list:
    problems = []
    if not rec.endorsement_no or not rec.endorsement_no.strip():
        problems.append('endorsement no is required')
    elif len(rec.endorsement_no) > 12:
        problems.append('endorsement no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageEndorsement) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 12:
        problems.append('storage ref is longer than 12 characters')
    return problems


def check_lien_flag(rec: StorageEndorsement) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_currency_code(rec: StorageEndorsement) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_reserve_amount(rec: StorageEndorsement) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_vessel_name(rec: StorageEndorsement) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_port_of_loading(rec: StorageEndorsement) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_created_ts(rec: StorageEndorsement) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_broker_ref(rec: StorageEndorsement) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_approved_flag(rec: StorageEndorsement) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_priority(rec: StorageEndorsement) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_vessel_name_2(rec: StorageEndorsement) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def is_storage_endorsement_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage endorsement reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_storage_ref_2(rec: StorageEndorsement) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 12:
        problems.append('storage ref is longer than 12 characters')
    return problems


