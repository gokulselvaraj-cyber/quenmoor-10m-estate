"""validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_endorsement_models import LiabilityEndorsement


def check_endorsement_no(rec: LiabilityEndorsement) -> list:
    problems = []
    if not rec.endorsement_no or not rec.endorsement_no.strip():
        problems.append('endorsement no is required')
    elif len(rec.endorsement_no) > 12:
        problems.append('endorsement no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityEndorsement) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 16:
        problems.append('liability ref is longer than 16 characters')
    return problems


def check_insured_name(rec: LiabilityEndorsement) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_remarks(rec: LiabilityEndorsement) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_created_by(rec: LiabilityEndorsement) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_net_amount(rec: LiabilityEndorsement) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_country_code(rec: LiabilityEndorsement) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_cancelled_flag(rec: LiabilityEndorsement) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_port_of_discharge(rec: LiabilityEndorsement) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_settlement_date(rec: LiabilityEndorsement) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_status_code(rec: LiabilityEndorsement) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_effective_date(rec: LiabilityEndorsement) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_settlement_date_2(rec: LiabilityEndorsement) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_liability_ref_2(rec: LiabilityEndorsement) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 16:
        problems.append('liability ref is longer than 16 characters')
    return problems


def check_created_by_2(rec: LiabilityEndorsement) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def is_liability_endorsement_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability endorsement reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_net_amount_2(rec: LiabilityEndorsement) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


