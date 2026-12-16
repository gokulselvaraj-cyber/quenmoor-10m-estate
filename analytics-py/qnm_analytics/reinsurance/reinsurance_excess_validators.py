"""validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_excess_models import ReinsuranceExcess


def check_excess_no(rec: ReinsuranceExcess) -> list:
    problems = []
    if not rec.excess_no or not rec.excess_no.strip():
        problems.append('excess no is required')
    elif len(rec.excess_no) > 12:
        problems.append('excess no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceExcess) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 16:
        problems.append('reinsurance ref is longer than 16 characters')
    return problems


def check_created_ts(rec: ReinsuranceExcess) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_remarks(rec: ReinsuranceExcess) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_tax_amount(rec: ReinsuranceExcess) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_net_amount(rec: ReinsuranceExcess) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_currency_code(rec: ReinsuranceExcess) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_lien_flag(rec: ReinsuranceExcess) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_quantity(rec: ReinsuranceExcess) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_priority(rec: ReinsuranceExcess) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_expiry_date(rec: ReinsuranceExcess) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_created_by(rec: ReinsuranceExcess) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_updated_ts(rec: ReinsuranceExcess) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_gross_amount(rec: ReinsuranceExcess) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


