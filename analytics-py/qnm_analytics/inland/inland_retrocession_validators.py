"""validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_retrocession_models import InlandRetrocession


def check_retrocession_no(rec: InlandRetrocession) -> list:
    problems = []
    if not rec.retrocession_no or not rec.retrocession_no.strip():
        problems.append('retrocession no is required')
    elif len(rec.retrocession_no) > 12:
        problems.append('retrocession no is longer than 12 characters')
    return problems


def check_inland_ref(rec: InlandRetrocession) -> list:
    problems = []
    if not rec.inland_ref or not rec.inland_ref.strip():
        problems.append('inland ref is required')
    elif len(rec.inland_ref) > 10:
        problems.append('inland ref is longer than 10 characters')
    return problems


def check_settlement_date(rec: InlandRetrocession) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_port_of_discharge(rec: InlandRetrocession) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_contact_email(rec: InlandRetrocession) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_port_of_loading(rec: InlandRetrocession) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_lien_flag(rec: InlandRetrocession) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_vessel_name(rec: InlandRetrocession) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_treaty_ref(rec: InlandRetrocession) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_expiry_date(rec: InlandRetrocession) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_updated_ts(rec: InlandRetrocession) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_rate_pct(rec: InlandRetrocession) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_sum_insured(rec: InlandRetrocession) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


