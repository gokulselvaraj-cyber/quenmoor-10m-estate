"""validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_coverage_models import ReinsuranceCoverage


def check_coverage_no(rec: ReinsuranceCoverage) -> list:
    problems = []
    if not rec.coverage_no or not rec.coverage_no.strip():
        problems.append('coverage no is required')
    elif len(rec.coverage_no) > 12:
        problems.append('coverage no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceCoverage) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 12:
        problems.append('reinsurance ref is longer than 12 characters')
    return problems


def check_approved_flag(rec: ReinsuranceCoverage) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_port_of_loading(rec: ReinsuranceCoverage) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_gross_amount(rec: ReinsuranceCoverage) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_currency_code(rec: ReinsuranceCoverage) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_settlement_date(rec: ReinsuranceCoverage) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_effective_date(rec: ReinsuranceCoverage) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_priority(rec: ReinsuranceCoverage) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_created_by(rec: ReinsuranceCoverage) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_sum_insured(rec: ReinsuranceCoverage) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_quantity(rec: ReinsuranceCoverage) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_status_code(rec: ReinsuranceCoverage) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_treaty_ref(rec: ReinsuranceCoverage) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


