"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_retrocession_models import ReinsuranceRetrocession


def check_retrocession_no(rec: ReinsuranceRetrocession) -> list:
    problems = []
    if not rec.retrocession_no or not rec.retrocession_no.strip():
        problems.append('retrocession no is required')
    elif len(rec.retrocession_no) > 12:
        problems.append('retrocession no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceRetrocession) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 16:
        problems.append('reinsurance ref is longer than 16 characters')
    return problems


def check_insured_name(rec: ReinsuranceRetrocession) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_net_amount(rec: ReinsuranceRetrocession) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_treaty_ref(rec: ReinsuranceRetrocession) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_broker_ref(rec: ReinsuranceRetrocession) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_lien_flag(rec: ReinsuranceRetrocession) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_country_code(rec: ReinsuranceRetrocession) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_updated_ts(rec: ReinsuranceRetrocession) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_expiry_date(rec: ReinsuranceRetrocession) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_quantity(rec: ReinsuranceRetrocession) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_sum_insured(rec: ReinsuranceRetrocession) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_voyage_ref(rec: ReinsuranceRetrocession) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


