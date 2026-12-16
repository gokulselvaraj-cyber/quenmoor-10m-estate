"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_condition_models import InlandCondition


def check_condition_no(rec: InlandCondition) -> list:
    problems = []
    if not rec.condition_no or not rec.condition_no.strip():
        problems.append('condition no is required')
    elif len(rec.condition_no) > 12:
        problems.append('condition no is longer than 12 characters')
    return problems


def check_inland_ref(rec: InlandCondition) -> list:
    problems = []
    if not rec.inland_ref or not rec.inland_ref.strip():
        problems.append('inland ref is required')
    elif len(rec.inland_ref) > 12:
        problems.append('inland ref is longer than 12 characters')
    return problems


def check_priority(rec: InlandCondition) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_lien_flag(rec: InlandCondition) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_weight_kg(rec: InlandCondition) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_gross_amount(rec: InlandCondition) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_settlement_date(rec: InlandCondition) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_country_code(rec: InlandCondition) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_status_code(rec: InlandCondition) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_expiry_date(rec: InlandCondition) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_remarks(rec: InlandCondition) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_remarks_2(rec: InlandCondition) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_remarks_3(rec: InlandCondition) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_status_code_2(rec: InlandCondition) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_remarks_4(rec: InlandCondition) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_condition_no_2(rec: InlandCondition) -> list:
    problems = []
    if not rec.condition_no or not rec.condition_no.strip():
        problems.append('condition no is required')
    elif len(rec.condition_no) > 12:
        problems.append('condition no is longer than 12 characters')
    return problems


