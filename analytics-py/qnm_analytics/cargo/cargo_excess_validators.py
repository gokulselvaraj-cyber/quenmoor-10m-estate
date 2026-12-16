"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_excess_models import CargoExcess


def check_excess_no(rec: CargoExcess) -> list:
    problems = []
    if not rec.excess_no or not rec.excess_no.strip():
        problems.append('excess no is required')
    elif len(rec.excess_no) > 12:
        problems.append('excess no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoExcess) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 16:
        problems.append('cargo ref is longer than 16 characters')
    return problems


def check_updated_ts(rec: CargoExcess) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_broker_ref(rec: CargoExcess) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_settlement_date(rec: CargoExcess) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_port_of_discharge(rec: CargoExcess) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_treaty_ref(rec: CargoExcess) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_cancelled_flag(rec: CargoExcess) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_vessel_name(rec: CargoExcess) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_deductible_amount(rec: CargoExcess) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_vessel_name_2(rec: CargoExcess) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_broker_ref_2(rec: CargoExcess) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def is_cargo_excess_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo excess reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


