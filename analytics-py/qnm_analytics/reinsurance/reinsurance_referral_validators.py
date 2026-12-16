"""validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_referral_models import ReinsuranceReferral


def check_referral_no(rec: ReinsuranceReferral) -> list:
    problems = []
    if not rec.referral_no or not rec.referral_no.strip():
        problems.append('referral no is required')
    elif len(rec.referral_no) > 12:
        problems.append('referral no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceReferral) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 16:
        problems.append('reinsurance ref is longer than 16 characters')
    return problems


def check_gross_amount(rec: ReinsuranceReferral) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_status_code(rec: ReinsuranceReferral) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_sum_insured(rec: ReinsuranceReferral) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_lien_flag(rec: ReinsuranceReferral) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_settlement_date(rec: ReinsuranceReferral) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_treaty_ref(rec: ReinsuranceReferral) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_currency_code(rec: ReinsuranceReferral) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_deductible_amount(rec: ReinsuranceReferral) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_line_count(rec: ReinsuranceReferral) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_expiry_date(rec: ReinsuranceReferral) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


