"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_surveyor_models import InlandSurveyor


def check_surveyor_no(rec: InlandSurveyor) -> list:
    problems = []
    if not rec.surveyor_no or not rec.surveyor_no.strip():
        problems.append('surveyor no is required')
    elif len(rec.surveyor_no) > 12:
        problems.append('surveyor no is longer than 12 characters')
    return problems


def check_inland_ref(rec: InlandSurveyor) -> list:
    problems = []
    if not rec.inland_ref or not rec.inland_ref.strip():
        problems.append('inland ref is required')
    elif len(rec.inland_ref) > 16:
        problems.append('inland ref is longer than 16 characters')
    return problems


def check_lien_flag(rec: InlandSurveyor) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_quantity(rec: InlandSurveyor) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_insured_name(rec: InlandSurveyor) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_broker_ref(rec: InlandSurveyor) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_remarks(rec: InlandSurveyor) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_treaty_ref(rec: InlandSurveyor) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_cancelled_flag(rec: InlandSurveyor) -> list:
    problems = []
    pass  # flags are always valid
    return problems


