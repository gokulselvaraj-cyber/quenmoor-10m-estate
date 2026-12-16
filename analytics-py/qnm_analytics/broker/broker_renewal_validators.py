"""validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_renewal_models import BrokerRenewal


def check_renewal_no(rec: BrokerRenewal) -> list:
    problems = []
    if not rec.renewal_no or not rec.renewal_no.strip():
        problems.append('renewal no is required')
    elif len(rec.renewal_no) > 12:
        problems.append('renewal no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerRenewal) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 12:
        problems.append('broker ref is longer than 12 characters')
    return problems


def check_country_code(rec: BrokerRenewal) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_deductible_amount(rec: BrokerRenewal) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_peril_code(rec: BrokerRenewal) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_remarks(rec: BrokerRenewal) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_gross_amount(rec: BrokerRenewal) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_updated_ts(rec: BrokerRenewal) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_expiry_date(rec: BrokerRenewal) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_approved_flag(rec: BrokerRenewal) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_created_by(rec: BrokerRenewal) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_container_count(rec: BrokerRenewal) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


