"""validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_currency_models import CargoCurrency


def check_currency_no(rec: CargoCurrency) -> list:
    problems = []
    if not rec.currency_no or not rec.currency_no.strip():
        problems.append('currency no is required')
    elif len(rec.currency_no) > 12:
        problems.append('currency no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoCurrency) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 12:
        problems.append('cargo ref is longer than 12 characters')
    return problems


def check_deductible_amount(rec: CargoCurrency) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_gross_weight_kg(rec: CargoCurrency) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_sum_insured(rec: CargoCurrency) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_peril_code(rec: CargoCurrency) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_lien_flag(rec: CargoCurrency) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_container_count(rec: CargoCurrency) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_contact_email(rec: CargoCurrency) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_tax_amount(rec: CargoCurrency) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_cancelled_flag(rec: CargoCurrency) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_broker_ref(rec: CargoCurrency) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_port_of_discharge(rec: CargoCurrency) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


