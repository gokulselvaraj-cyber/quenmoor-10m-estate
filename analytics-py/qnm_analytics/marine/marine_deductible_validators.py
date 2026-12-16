"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_deductible_models import MarineDeductible


def check_deductible_no(rec: MarineDeductible) -> list:
    problems = []
    if not rec.deductible_no or not rec.deductible_no.strip():
        problems.append('deductible no is required')
    elif len(rec.deductible_no) > 12:
        problems.append('deductible no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineDeductible) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 12:
        problems.append('marine ref is longer than 12 characters')
    return problems


def check_created_by(rec: MarineDeductible) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_created_ts(rec: MarineDeductible) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_line_count(rec: MarineDeductible) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_sum_insured(rec: MarineDeductible) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_updated_ts(rec: MarineDeductible) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_status_code(rec: MarineDeductible) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_reserve_amount(rec: MarineDeductible) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_insured_name(rec: MarineDeductible) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_port_of_discharge(rec: MarineDeductible) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_cancelled_flag(rec: MarineDeductible) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_amount(rec: MarineDeductible) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_priority(rec: MarineDeductible) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


