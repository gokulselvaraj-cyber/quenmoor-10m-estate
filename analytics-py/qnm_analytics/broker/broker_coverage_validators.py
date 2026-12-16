"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_coverage_models import BrokerCoverage


def check_coverage_no(rec: BrokerCoverage) -> list:
    problems = []
    if not rec.coverage_no or not rec.coverage_no.strip():
        problems.append('coverage no is required')
    elif len(rec.coverage_no) > 12:
        problems.append('coverage no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerCoverage) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 16:
        problems.append('broker ref is longer than 16 characters')
    return problems


def check_created_by(rec: BrokerCoverage) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_rate_pct(rec: BrokerCoverage) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_expiry_date(rec: BrokerCoverage) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_cargo_class(rec: BrokerCoverage) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_cancelled_flag(rec: BrokerCoverage) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_port_of_discharge(rec: BrokerCoverage) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_effective_date(rec: BrokerCoverage) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_remarks(rec: BrokerCoverage) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_deductible_amount(rec: BrokerCoverage) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_treaty_ref(rec: BrokerCoverage) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_quantity(rec: BrokerCoverage) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_approved_flag(rec: BrokerCoverage) -> list:
    problems = []
    pass  # flags are always valid
    return problems


