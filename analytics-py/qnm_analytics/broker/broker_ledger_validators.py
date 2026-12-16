"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_ledger_models import BrokerLedger


def check_ledger_no(rec: BrokerLedger) -> list:
    problems = []
    if not rec.ledger_no or not rec.ledger_no.strip():
        problems.append('ledger no is required')
    elif len(rec.ledger_no) > 12:
        problems.append('ledger no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerLedger) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 10:
        problems.append('broker ref is longer than 10 characters')
    return problems


def check_net_amount(rec: BrokerLedger) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_quantity(rec: BrokerLedger) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_expiry_date(rec: BrokerLedger) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_vessel_name(rec: BrokerLedger) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_lien_flag(rec: BrokerLedger) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_priority(rec: BrokerLedger) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_gross_weight_kg(rec: BrokerLedger) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_treaty_ref(rec: BrokerLedger) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_approved_flag(rec: BrokerLedger) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_created_ts(rec: BrokerLedger) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_settlement_date(rec: BrokerLedger) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_cargo_class(rec: BrokerLedger) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


