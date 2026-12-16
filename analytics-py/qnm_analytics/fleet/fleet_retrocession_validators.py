"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_retrocession_models import FleetRetrocession


def check_retrocession_no(rec: FleetRetrocession) -> list:
    problems = []
    if not rec.retrocession_no or not rec.retrocession_no.strip():
        problems.append('retrocession no is required')
    elif len(rec.retrocession_no) > 12:
        problems.append('retrocession no is longer than 12 characters')
    return problems


def check_fleet_ref(rec: FleetRetrocession) -> list:
    problems = []
    if not rec.fleet_ref or not rec.fleet_ref.strip():
        problems.append('fleet ref is required')
    elif len(rec.fleet_ref) > 12:
        problems.append('fleet ref is longer than 12 characters')
    return problems


def check_country_code(rec: FleetRetrocession) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_effective_date(rec: FleetRetrocession) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_deductible_amount(rec: FleetRetrocession) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_insured_name(rec: FleetRetrocession) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_surveyor_ref(rec: FleetRetrocession) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_quantity(rec: FleetRetrocession) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_remarks(rec: FleetRetrocession) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_updated_ts(rec: FleetRetrocession) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_port_of_loading(rec: FleetRetrocession) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


