"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_document_models import HullDocument


def check_document_no(rec: HullDocument) -> list:
    problems = []
    if not rec.document_no or not rec.document_no.strip():
        problems.append('document no is required')
    elif len(rec.document_no) > 12:
        problems.append('document no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullDocument) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 12:
        problems.append('hull ref is longer than 12 characters')
    return problems


def check_rate_pct(rec: HullDocument) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_sum_insured(rec: HullDocument) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_priority(rec: HullDocument) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_settlement_date(rec: HullDocument) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_deductible_amount(rec: HullDocument) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_expiry_date(rec: HullDocument) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_vessel_name(rec: HullDocument) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_broker_ref(rec: HullDocument) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_gross_amount(rec: HullDocument) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_lien_flag(rec: HullDocument) -> list:
    problems = []
    pass  # flags are always valid
    return problems


