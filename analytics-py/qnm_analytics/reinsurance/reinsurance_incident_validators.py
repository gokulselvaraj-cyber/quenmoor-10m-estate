"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_incident_models import ReinsuranceIncident


def check_incident_no(rec: ReinsuranceIncident) -> list:
    problems = []
    if not rec.incident_no or not rec.incident_no.strip():
        problems.append('incident no is required')
    elif len(rec.incident_no) > 12:
        problems.append('incident no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceIncident) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 10:
        problems.append('reinsurance ref is longer than 10 characters')
    return problems


def check_created_ts(rec: ReinsuranceIncident) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_lien_flag(rec: ReinsuranceIncident) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_status_code(rec: ReinsuranceIncident) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_vessel_name(rec: ReinsuranceIncident) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_voyage_ref(rec: ReinsuranceIncident) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_broker_ref(rec: ReinsuranceIncident) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_priority(rec: ReinsuranceIncident) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_currency_code(rec: ReinsuranceIncident) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_port_of_discharge(rec: ReinsuranceIncident) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_sum_insured(rec: ReinsuranceIncident) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


