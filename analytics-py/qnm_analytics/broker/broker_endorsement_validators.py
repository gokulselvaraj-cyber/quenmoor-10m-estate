"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_endorsement_models import BrokerEndorsement


def check_endorsement_no(rec: BrokerEndorsement) -> list:
    problems = []
    if not rec.endorsement_no or not rec.endorsement_no.strip():
        problems.append('endorsement no is required')
    elif len(rec.endorsement_no) > 12:
        problems.append('endorsement no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerEndorsement) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 10:
        problems.append('broker ref is longer than 10 characters')
    return problems


def check_effective_date(rec: BrokerEndorsement) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_currency_code(rec: BrokerEndorsement) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_gross_amount(rec: BrokerEndorsement) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_created_ts(rec: BrokerEndorsement) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_updated_ts(rec: BrokerEndorsement) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_quantity(rec: BrokerEndorsement) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_deductible_amount(rec: BrokerEndorsement) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_port_of_loading(rec: BrokerEndorsement) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_gross_weight_kg(rec: BrokerEndorsement) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_created_by(rec: BrokerEndorsement) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


