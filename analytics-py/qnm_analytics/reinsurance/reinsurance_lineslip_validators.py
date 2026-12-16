"""validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_lineslip_models import ReinsuranceLineslip


def check_lineslip_no(rec: ReinsuranceLineslip) -> list:
    problems = []
    if not rec.lineslip_no or not rec.lineslip_no.strip():
        problems.append('lineslip no is required')
    elif len(rec.lineslip_no) > 12:
        problems.append('lineslip no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceLineslip) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 12:
        problems.append('reinsurance ref is longer than 12 characters')
    return problems


def check_broker_ref(rec: ReinsuranceLineslip) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_tax_amount(rec: ReinsuranceLineslip) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_priority(rec: ReinsuranceLineslip) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_created_ts(rec: ReinsuranceLineslip) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_line_count(rec: ReinsuranceLineslip) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_currency_code(rec: ReinsuranceLineslip) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_updated_ts(rec: ReinsuranceLineslip) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_country_code(rec: ReinsuranceLineslip) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_surveyor_ref(rec: ReinsuranceLineslip) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


