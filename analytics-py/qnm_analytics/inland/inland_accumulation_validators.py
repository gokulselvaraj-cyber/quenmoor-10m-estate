"""validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_accumulation_models import InlandAccumulation


def check_accumulation_no(rec: InlandAccumulation) -> list:
    problems = []
    if not rec.accumulation_no or not rec.accumulation_no.strip():
        problems.append('accumulation no is required')
    elif len(rec.accumulation_no) > 12:
        problems.append('accumulation no is longer than 12 characters')
    return problems


def check_inland_ref(rec: InlandAccumulation) -> list:
    problems = []
    if not rec.inland_ref or not rec.inland_ref.strip():
        problems.append('inland ref is required')
    elif len(rec.inland_ref) > 12:
        problems.append('inland ref is longer than 12 characters')
    return problems


def check_voyage_ref(rec: InlandAccumulation) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_gross_amount(rec: InlandAccumulation) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_expiry_date(rec: InlandAccumulation) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_line_count(rec: InlandAccumulation) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_approved_flag(rec: InlandAccumulation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_surveyor_ref(rec: InlandAccumulation) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_gross_weight_kg(rec: InlandAccumulation) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_lien_flag(rec: InlandAccumulation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_net_amount(rec: InlandAccumulation) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_vessel_name(rec: InlandAccumulation) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_cargo_class(rec: InlandAccumulation) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_port_of_loading(rec: InlandAccumulation) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_lien_flag_2(rec: InlandAccumulation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_approved_flag_2(rec: InlandAccumulation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_expiry_date_2(rec: InlandAccumulation) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_expiry_date_3(rec: InlandAccumulation) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_voyage_ref_2(rec: InlandAccumulation) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


