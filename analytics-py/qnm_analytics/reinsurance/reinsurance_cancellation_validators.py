"""validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_cancellation_models import ReinsuranceCancellation


def check_cancellation_no(rec: ReinsuranceCancellation) -> list:
    problems = []
    if not rec.cancellation_no or not rec.cancellation_no.strip():
        problems.append('cancellation no is required')
    elif len(rec.cancellation_no) > 12:
        problems.append('cancellation no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceCancellation) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 16:
        problems.append('reinsurance ref is longer than 16 characters')
    return problems


def check_created_by(rec: ReinsuranceCancellation) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_contact_email(rec: ReinsuranceCancellation) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_updated_ts(rec: ReinsuranceCancellation) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_status_code(rec: ReinsuranceCancellation) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_quantity(rec: ReinsuranceCancellation) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_gross_weight_kg(rec: ReinsuranceCancellation) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_currency_code(rec: ReinsuranceCancellation) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_port_of_loading(rec: ReinsuranceCancellation) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_sum_insured(rec: ReinsuranceCancellation) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_surveyor_ref(rec: ReinsuranceCancellation) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_approved_flag(rec: ReinsuranceCancellation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_reserve_amount(rec: ReinsuranceCancellation) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_approved_flag_2(rec: ReinsuranceCancellation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_approved_flag_3(rec: ReinsuranceCancellation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


