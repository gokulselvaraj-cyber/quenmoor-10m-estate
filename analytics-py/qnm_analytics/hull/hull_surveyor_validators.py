"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_surveyor_models import HullSurveyor


def check_surveyor_no(rec: HullSurveyor) -> list:
    problems = []
    if not rec.surveyor_no or not rec.surveyor_no.strip():
        problems.append('surveyor no is required')
    elif len(rec.surveyor_no) > 12:
        problems.append('surveyor no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullSurveyor) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 10:
        problems.append('hull ref is longer than 10 characters')
    return problems


def check_remarks(rec: HullSurveyor) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_lien_flag(rec: HullSurveyor) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_contact_email(rec: HullSurveyor) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_port_of_discharge(rec: HullSurveyor) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_expiry_date(rec: HullSurveyor) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_created_by(rec: HullSurveyor) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_sum_insured(rec: HullSurveyor) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_quantity(rec: HullSurveyor) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_settlement_date(rec: HullSurveyor) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_cargo_class(rec: HullSurveyor) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_gross_amount(rec: HullSurveyor) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


