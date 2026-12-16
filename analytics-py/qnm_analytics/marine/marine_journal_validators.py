"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_journal_models import MarineJournal


def check_journal_no(rec: MarineJournal) -> list:
    problems = []
    if not rec.journal_no or not rec.journal_no.strip():
        problems.append('journal no is required')
    elif len(rec.journal_no) > 12:
        problems.append('journal no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineJournal) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 16:
        problems.append('marine ref is longer than 16 characters')
    return problems


def check_country_code(rec: MarineJournal) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_created_ts(rec: MarineJournal) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_tax_amount(rec: MarineJournal) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_currency_code(rec: MarineJournal) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_status_code(rec: MarineJournal) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_approved_flag(rec: MarineJournal) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_weight_kg(rec: MarineJournal) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


