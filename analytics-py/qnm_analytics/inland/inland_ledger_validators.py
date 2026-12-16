"""validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_ledger_models import InlandLedger


def check_ledger_no(rec: InlandLedger) -> list:
    problems = []
    if not rec.ledger_no or not rec.ledger_no.strip():
        problems.append('ledger no is required')
    elif len(rec.ledger_no) > 12:
        problems.append('ledger no is longer than 12 characters')
    return problems


def check_inland_ref(rec: InlandLedger) -> list:
    problems = []
    if not rec.inland_ref or not rec.inland_ref.strip():
        problems.append('inland ref is required')
    elif len(rec.inland_ref) > 12:
        problems.append('inland ref is longer than 12 characters')
    return problems


def check_country_code(rec: InlandLedger) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_vessel_name(rec: InlandLedger) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_cancelled_flag(rec: InlandLedger) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_voyage_ref(rec: InlandLedger) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_insured_name(rec: InlandLedger) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_cargo_class(rec: InlandLedger) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_peril_code(rec: InlandLedger) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_updated_ts(rec: InlandLedger) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_approved_flag(rec: InlandLedger) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_container_count(rec: InlandLedger) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_quantity(rec: InlandLedger) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_rate_pct(rec: InlandLedger) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


