"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_carrier_models import MarineCarrier


def check_carrier_no(rec: MarineCarrier) -> list:
    problems = []
    if not rec.carrier_no or not rec.carrier_no.strip():
        problems.append('carrier no is required')
    elif len(rec.carrier_no) > 12:
        problems.append('carrier no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineCarrier) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 10:
        problems.append('marine ref is longer than 10 characters')
    return problems


def check_currency_code(rec: MarineCarrier) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_priority(rec: MarineCarrier) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_line_count(rec: MarineCarrier) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_port_of_discharge(rec: MarineCarrier) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_country_code(rec: MarineCarrier) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_port_of_loading(rec: MarineCarrier) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_updated_ts(rec: MarineCarrier) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_insured_name(rec: MarineCarrier) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_settlement_date(rec: MarineCarrier) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_gross_weight_kg(rec: MarineCarrier) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_broker_ref(rec: MarineCarrier) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_cancelled_flag(rec: MarineCarrier) -> list:
    problems = []
    pass  # flags are always valid
    return problems


