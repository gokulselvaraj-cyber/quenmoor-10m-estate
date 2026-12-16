"""validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_audit_models import CargoAudit


def check_audit_no(rec: CargoAudit) -> list:
    problems = []
    if not rec.audit_no or not rec.audit_no.strip():
        problems.append('audit no is required')
    elif len(rec.audit_no) > 12:
        problems.append('audit no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoAudit) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 12:
        problems.append('cargo ref is longer than 12 characters')
    return problems


def check_lien_flag(rec: CargoAudit) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_country_code(rec: CargoAudit) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_settlement_date(rec: CargoAudit) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_reserve_amount(rec: CargoAudit) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_broker_ref(rec: CargoAudit) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_insured_name(rec: CargoAudit) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_approved_flag(rec: CargoAudit) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_vessel_name(rec: CargoAudit) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_effective_date(rec: CargoAudit) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_net_amount(rec: CargoAudit) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


