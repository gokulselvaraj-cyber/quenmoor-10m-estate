"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_coverage_models import LiabilityCoverage


def check_coverage_no(rec: LiabilityCoverage) -> list:
    problems = []
    if not rec.coverage_no or not rec.coverage_no.strip():
        problems.append('coverage no is required')
    elif len(rec.coverage_no) > 12:
        problems.append('coverage no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityCoverage) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 10:
        problems.append('liability ref is longer than 10 characters')
    return problems


def check_effective_date(rec: LiabilityCoverage) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_remarks(rec: LiabilityCoverage) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_status_code(rec: LiabilityCoverage) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_broker_ref(rec: LiabilityCoverage) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_cancelled_flag(rec: LiabilityCoverage) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_amount(rec: LiabilityCoverage) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_updated_ts(rec: LiabilityCoverage) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_voyage_ref(rec: LiabilityCoverage) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


