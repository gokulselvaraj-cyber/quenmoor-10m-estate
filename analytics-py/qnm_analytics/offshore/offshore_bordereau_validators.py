"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_bordereau_models import OffshoreBordereau


def check_bordereau_no(rec: OffshoreBordereau) -> list:
    problems = []
    if not rec.bordereau_no or not rec.bordereau_no.strip():
        problems.append('bordereau no is required')
    elif len(rec.bordereau_no) > 12:
        problems.append('bordereau no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreBordereau) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 12:
        problems.append('offshore ref is longer than 12 characters')
    return problems


def check_effective_date(rec: OffshoreBordereau) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_gross_amount(rec: OffshoreBordereau) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_lien_flag(rec: OffshoreBordereau) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_deductible_amount(rec: OffshoreBordereau) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_vessel_name(rec: OffshoreBordereau) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_reserve_amount(rec: OffshoreBordereau) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_insured_name(rec: OffshoreBordereau) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


