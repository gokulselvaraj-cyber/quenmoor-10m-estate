"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_accumulation_models import LiabilityAccumulation


def check_accumulation_no(rec: LiabilityAccumulation) -> list:
    problems = []
    if not rec.accumulation_no or not rec.accumulation_no.strip():
        problems.append('accumulation no is required')
    elif len(rec.accumulation_no) > 12:
        problems.append('accumulation no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityAccumulation) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 16:
        problems.append('liability ref is longer than 16 characters')
    return problems


def check_created_by(rec: LiabilityAccumulation) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_approved_flag(rec: LiabilityAccumulation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_cancelled_flag(rec: LiabilityAccumulation) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_vessel_name(rec: LiabilityAccumulation) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_port_of_discharge(rec: LiabilityAccumulation) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_cargo_class(rec: LiabilityAccumulation) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_gross_amount(rec: LiabilityAccumulation) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_port_of_loading(rec: LiabilityAccumulation) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_broker_ref(rec: LiabilityAccumulation) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_line_count(rec: LiabilityAccumulation) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_net_amount(rec: LiabilityAccumulation) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_priority(rec: LiabilityAccumulation) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


