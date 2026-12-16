"""validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_renewal_models import CargoRenewal


def check_renewal_no(rec: CargoRenewal) -> list:
    problems = []
    if not rec.renewal_no or not rec.renewal_no.strip():
        problems.append('renewal no is required')
    elif len(rec.renewal_no) > 12:
        problems.append('renewal no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoRenewal) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 16:
        problems.append('cargo ref is longer than 16 characters')
    return problems


def check_surveyor_ref(rec: CargoRenewal) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_line_count(rec: CargoRenewal) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_gross_amount(rec: CargoRenewal) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_container_count(rec: CargoRenewal) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_cargo_class(rec: CargoRenewal) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_net_amount(rec: CargoRenewal) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_peril_code(rec: CargoRenewal) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_insured_name(rec: CargoRenewal) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_rate_pct(rec: CargoRenewal) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


