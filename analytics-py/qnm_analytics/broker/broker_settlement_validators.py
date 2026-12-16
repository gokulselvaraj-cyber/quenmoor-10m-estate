"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_settlement_models import BrokerSettlement


def check_settlement_no(rec: BrokerSettlement) -> list:
    problems = []
    if not rec.settlement_no or not rec.settlement_no.strip():
        problems.append('settlement no is required')
    elif len(rec.settlement_no) > 12:
        problems.append('settlement no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerSettlement) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 16:
        problems.append('broker ref is longer than 16 characters')
    return problems


def check_peril_code(rec: BrokerSettlement) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_quantity(rec: BrokerSettlement) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_reserve_amount(rec: BrokerSettlement) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_lien_flag(rec: BrokerSettlement) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_remarks(rec: BrokerSettlement) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_cancelled_flag(rec: BrokerSettlement) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_effective_date(rec: BrokerSettlement) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_port_of_loading(rec: BrokerSettlement) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_voyage_ref(rec: BrokerSettlement) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


