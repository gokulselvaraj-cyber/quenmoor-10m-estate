"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_endorsement_models import HullEndorsement


def check_endorsement_no(rec: HullEndorsement) -> list:
    problems = []
    if not rec.endorsement_no or not rec.endorsement_no.strip():
        problems.append('endorsement no is required')
    elif len(rec.endorsement_no) > 12:
        problems.append('endorsement no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullEndorsement) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 12:
        problems.append('hull ref is longer than 12 characters')
    return problems


def check_insured_name(rec: HullEndorsement) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_deductible_amount(rec: HullEndorsement) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_quantity(rec: HullEndorsement) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_status_code(rec: HullEndorsement) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_broker_ref(rec: HullEndorsement) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_currency_code(rec: HullEndorsement) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_reserve_amount(rec: HullEndorsement) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_cancelled_flag(rec: HullEndorsement) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_lien_flag(rec: HullEndorsement) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_sum_insured(rec: HullEndorsement) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


