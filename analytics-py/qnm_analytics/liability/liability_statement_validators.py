"""validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_statement_models import LiabilityStatement


def check_statement_no(rec: LiabilityStatement) -> list:
    problems = []
    if not rec.statement_no or not rec.statement_no.strip():
        problems.append('statement no is required')
    elif len(rec.statement_no) > 12:
        problems.append('statement no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityStatement) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 10:
        problems.append('liability ref is longer than 10 characters')
    return problems


def check_effective_date(rec: LiabilityStatement) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_rate_pct(rec: LiabilityStatement) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_sum_insured(rec: LiabilityStatement) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_gross_amount(rec: LiabilityStatement) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_currency_code(rec: LiabilityStatement) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_created_ts(rec: LiabilityStatement) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_contact_email(rec: LiabilityStatement) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_treaty_ref(rec: LiabilityStatement) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


