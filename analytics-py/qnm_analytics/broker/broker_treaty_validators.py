"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_treaty_models import BrokerTreaty


def check_treaty_no(rec: BrokerTreaty) -> list:
    problems = []
    if not rec.treaty_no or not rec.treaty_no.strip():
        problems.append('treaty no is required')
    elif len(rec.treaty_no) > 12:
        problems.append('treaty no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerTreaty) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 12:
        problems.append('broker ref is longer than 12 characters')
    return problems


def check_created_by(rec: BrokerTreaty) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_surveyor_ref(rec: BrokerTreaty) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_created_ts(rec: BrokerTreaty) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_line_count(rec: BrokerTreaty) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_priority(rec: BrokerTreaty) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_lien_flag(rec: BrokerTreaty) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_deductible_amount(rec: BrokerTreaty) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_currency_code(rec: BrokerTreaty) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_vessel_name(rec: BrokerTreaty) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_quantity(rec: BrokerTreaty) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_cancelled_flag(rec: BrokerTreaty) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_sum_insured(rec: BrokerTreaty) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


