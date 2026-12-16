"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_cession_models import ReinsuranceCession


def check_cession_no(rec: ReinsuranceCession) -> list:
    problems = []
    if not rec.cession_no or not rec.cession_no.strip():
        problems.append('cession no is required')
    elif len(rec.cession_no) > 12:
        problems.append('cession no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceCession) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 10:
        problems.append('reinsurance ref is longer than 10 characters')
    return problems


def check_country_code(rec: ReinsuranceCession) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_contact_email(rec: ReinsuranceCession) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_port_of_discharge(rec: ReinsuranceCession) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_status_code(rec: ReinsuranceCession) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_created_ts(rec: ReinsuranceCession) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_line_count(rec: ReinsuranceCession) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_expiry_date(rec: ReinsuranceCession) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_port_of_loading(rec: ReinsuranceCession) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_updated_ts(rec: ReinsuranceCession) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_approved_flag(rec: ReinsuranceCession) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_tax_amount(rec: ReinsuranceCession) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_gross_weight_kg(rec: ReinsuranceCession) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


