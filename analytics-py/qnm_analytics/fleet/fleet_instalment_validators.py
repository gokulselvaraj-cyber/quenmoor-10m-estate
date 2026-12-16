"""validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_instalment_models import FleetInstalment


def check_instalment_no(rec: FleetInstalment) -> list:
    problems = []
    if not rec.instalment_no or not rec.instalment_no.strip():
        problems.append('instalment no is required')
    elif len(rec.instalment_no) > 12:
        problems.append('instalment no is longer than 12 characters')
    return problems


def check_fleet_ref(rec: FleetInstalment) -> list:
    problems = []
    if not rec.fleet_ref or not rec.fleet_ref.strip():
        problems.append('fleet ref is required')
    elif len(rec.fleet_ref) > 16:
        problems.append('fleet ref is longer than 16 characters')
    return problems


def check_cancelled_flag(rec: FleetInstalment) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_reserve_amount(rec: FleetInstalment) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_updated_ts(rec: FleetInstalment) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_vessel_name(rec: FleetInstalment) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_container_count(rec: FleetInstalment) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_gross_amount(rec: FleetInstalment) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_sum_insured(rec: FleetInstalment) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_voyage_ref(rec: FleetInstalment) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_settlement_date(rec: FleetInstalment) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_quantity(rec: FleetInstalment) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_sum_insured_2(rec: FleetInstalment) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


