"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_policy_models import CargoPolicy


def check_policy_no(rec: CargoPolicy) -> list:
    problems = []
    if not rec.policy_no or not rec.policy_no.strip():
        problems.append('policy no is required')
    elif len(rec.policy_no) > 12:
        problems.append('policy no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoPolicy) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 16:
        problems.append('cargo ref is longer than 16 characters')
    return problems


def check_created_ts(rec: CargoPolicy) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_port_of_loading(rec: CargoPolicy) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_gross_amount(rec: CargoPolicy) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_settlement_date(rec: CargoPolicy) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_port_of_discharge(rec: CargoPolicy) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_cancelled_flag(rec: CargoPolicy) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_currency_code(rec: CargoPolicy) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_lien_flag(rec: CargoPolicy) -> list:
    problems = []
    pass  # flags are always valid
    return problems


