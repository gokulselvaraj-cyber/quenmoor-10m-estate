"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_condition_models import FleetCondition


def check_condition_no(rec: FleetCondition) -> list:
    problems = []
    if not rec.condition_no or not rec.condition_no.strip():
        problems.append('condition no is required')
    elif len(rec.condition_no) > 12:
        problems.append('condition no is longer than 12 characters')
    return problems


def check_fleet_ref(rec: FleetCondition) -> list:
    problems = []
    if not rec.fleet_ref or not rec.fleet_ref.strip():
        problems.append('fleet ref is required')
    elif len(rec.fleet_ref) > 12:
        problems.append('fleet ref is longer than 12 characters')
    return problems


def check_effective_date(rec: FleetCondition) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_quantity(rec: FleetCondition) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_reserve_amount(rec: FleetCondition) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_voyage_ref(rec: FleetCondition) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_vessel_name(rec: FleetCondition) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_remarks(rec: FleetCondition) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_gross_weight_kg(rec: FleetCondition) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_surveyor_ref(rec: FleetCondition) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_fleet_ref_2(rec: FleetCondition) -> list:
    problems = []
    if not rec.fleet_ref or not rec.fleet_ref.strip():
        problems.append('fleet ref is required')
    elif len(rec.fleet_ref) > 12:
        problems.append('fleet ref is longer than 12 characters')
    return problems


def is_fleet_condition_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet condition approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_condition_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet condition allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_gross_weight_kg_2(rec: FleetCondition) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_condition_no_2(rec: FleetCondition) -> list:
    problems = []
    if not rec.condition_no or not rec.condition_no.strip():
        problems.append('condition no is required')
    elif len(rec.condition_no) > 12:
        problems.append('condition no is longer than 12 characters')
    return problems


def is_fleet_condition_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet condition recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_effective_date_2(rec: FleetCondition) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_reserve_amount_2(rec: FleetCondition) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_gross_weight_kg_3(rec: FleetCondition) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_gross_weight_kg_4(rec: FleetCondition) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


