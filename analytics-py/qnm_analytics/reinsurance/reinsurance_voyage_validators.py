"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_voyage_models import ReinsuranceVoyage


def check_voyage_no(rec: ReinsuranceVoyage) -> list:
    problems = []
    if not rec.voyage_no or not rec.voyage_no.strip():
        problems.append('voyage no is required')
    elif len(rec.voyage_no) > 12:
        problems.append('voyage no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceVoyage) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 16:
        problems.append('reinsurance ref is longer than 16 characters')
    return problems


def check_created_ts(rec: ReinsuranceVoyage) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_port_of_loading(rec: ReinsuranceVoyage) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_expiry_date(rec: ReinsuranceVoyage) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_cargo_class(rec: ReinsuranceVoyage) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_approved_flag(rec: ReinsuranceVoyage) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_deductible_amount(rec: ReinsuranceVoyage) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_container_count(rec: ReinsuranceVoyage) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_line_count(rec: ReinsuranceVoyage) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_lien_flag(rec: ReinsuranceVoyage) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_amount(rec: ReinsuranceVoyage) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_voyage_ref(rec: ReinsuranceVoyage) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_port_of_discharge(rec: ReinsuranceVoyage) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


