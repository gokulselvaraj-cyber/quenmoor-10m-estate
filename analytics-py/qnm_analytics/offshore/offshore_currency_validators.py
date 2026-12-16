"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_currency_models import OffshoreCurrency


def check_currency_no(rec: OffshoreCurrency) -> list:
    problems = []
    if not rec.currency_no or not rec.currency_no.strip():
        problems.append('currency no is required')
    elif len(rec.currency_no) > 12:
        problems.append('currency no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreCurrency) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 16:
        problems.append('offshore ref is longer than 16 characters')
    return problems


def check_country_code(rec: OffshoreCurrency) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_line_count(rec: OffshoreCurrency) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_broker_ref(rec: OffshoreCurrency) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_voyage_ref(rec: OffshoreCurrency) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_treaty_ref(rec: OffshoreCurrency) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_port_of_loading(rec: OffshoreCurrency) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_gross_amount(rec: OffshoreCurrency) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_approved_flag(rec: OffshoreCurrency) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_quantity(rec: OffshoreCurrency) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_created_ts(rec: OffshoreCurrency) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_effective_date(rec: OffshoreCurrency) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_settlement_date(rec: OffshoreCurrency) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


