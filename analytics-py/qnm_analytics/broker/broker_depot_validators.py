"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_depot_models import BrokerDepot


def check_depot_no(rec: BrokerDepot) -> list:
    problems = []
    if not rec.depot_no or not rec.depot_no.strip():
        problems.append('depot no is required')
    elif len(rec.depot_no) > 12:
        problems.append('depot no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerDepot) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 16:
        problems.append('broker ref is longer than 16 characters')
    return problems


def check_port_of_loading(rec: BrokerDepot) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_approved_flag(rec: BrokerDepot) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_line_count(rec: BrokerDepot) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_remarks(rec: BrokerDepot) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_cancelled_flag(rec: BrokerDepot) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_amount(rec: BrokerDepot) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_net_amount(rec: BrokerDepot) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_treaty_ref(rec: BrokerDepot) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_effective_date(rec: BrokerDepot) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


