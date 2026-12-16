"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_renewal_models import MarineRenewal


def check_renewal_no(rec: MarineRenewal) -> list:
    problems = []
    if not rec.renewal_no or not rec.renewal_no.strip():
        problems.append('renewal no is required')
    elif len(rec.renewal_no) > 12:
        problems.append('renewal no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineRenewal) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 16:
        problems.append('marine ref is longer than 16 characters')
    return problems


def check_created_ts(rec: MarineRenewal) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_gross_amount(rec: MarineRenewal) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_broker_ref(rec: MarineRenewal) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_lien_flag(rec: MarineRenewal) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_contact_email(rec: MarineRenewal) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_insured_name(rec: MarineRenewal) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_port_of_discharge(rec: MarineRenewal) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_voyage_ref(rec: MarineRenewal) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_cancelled_flag(rec: MarineRenewal) -> list:
    problems = []
    pass  # flags are always valid
    return problems


