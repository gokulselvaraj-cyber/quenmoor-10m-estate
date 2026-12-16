"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_cession_models import FleetCession


def check_cession_no(rec: FleetCession) -> list:
    problems = []
    if not rec.cession_no or not rec.cession_no.strip():
        problems.append('cession no is required')
    elif len(rec.cession_no) > 12:
        problems.append('cession no is longer than 12 characters')
    return problems


def check_fleet_ref(rec: FleetCession) -> list:
    problems = []
    if not rec.fleet_ref or not rec.fleet_ref.strip():
        problems.append('fleet ref is required')
    elif len(rec.fleet_ref) > 10:
        problems.append('fleet ref is longer than 10 characters')
    return problems


def check_gross_weight_kg(rec: FleetCession) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_cancelled_flag(rec: FleetCession) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_approved_flag(rec: FleetCession) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_port_of_loading(rec: FleetCession) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_created_ts(rec: FleetCession) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_net_amount(rec: FleetCession) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_sum_insured(rec: FleetCession) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_treaty_ref(rec: FleetCession) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_remarks(rec: FleetCession) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_quantity(rec: FleetCession) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_lien_flag(rec: FleetCession) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_amount(rec: FleetCession) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


