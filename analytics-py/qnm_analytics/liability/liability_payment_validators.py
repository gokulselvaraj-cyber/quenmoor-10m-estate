"""validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_payment_models import LiabilityPayment


def check_payment_no(rec: LiabilityPayment) -> list:
    problems = []
    if not rec.payment_no or not rec.payment_no.strip():
        problems.append('payment no is required')
    elif len(rec.payment_no) > 12:
        problems.append('payment no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityPayment) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 10:
        problems.append('liability ref is longer than 10 characters')
    return problems


def check_treaty_ref(rec: LiabilityPayment) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_container_count(rec: LiabilityPayment) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_voyage_ref(rec: LiabilityPayment) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_reserve_amount(rec: LiabilityPayment) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_currency_code(rec: LiabilityPayment) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_surveyor_ref(rec: LiabilityPayment) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_lien_flag(rec: LiabilityPayment) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_peril_code(rec: LiabilityPayment) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_approved_flag(rec: LiabilityPayment) -> list:
    problems = []
    pass  # flags are always valid
    return problems


