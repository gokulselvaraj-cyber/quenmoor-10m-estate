"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_inspection_models import TransitInspection


def check_inspection_no(rec: TransitInspection) -> list:
    problems = []
    if not rec.inspection_no or not rec.inspection_no.strip():
        problems.append('inspection no is required')
    elif len(rec.inspection_no) > 12:
        problems.append('inspection no is longer than 12 characters')
    return problems


def check_transit_ref(rec: TransitInspection) -> list:
    problems = []
    if not rec.transit_ref or not rec.transit_ref.strip():
        problems.append('transit ref is required')
    elif len(rec.transit_ref) > 16:
        problems.append('transit ref is longer than 16 characters')
    return problems


def check_broker_ref(rec: TransitInspection) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_created_ts(rec: TransitInspection) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_line_count(rec: TransitInspection) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_contact_email(rec: TransitInspection) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_expiry_date(rec: TransitInspection) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_lien_flag(rec: TransitInspection) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_port_of_discharge(rec: TransitInspection) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


