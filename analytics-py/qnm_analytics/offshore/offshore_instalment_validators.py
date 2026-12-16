"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_instalment_models import OffshoreInstalment


def check_instalment_no(rec: OffshoreInstalment) -> list:
    problems = []
    if not rec.instalment_no or not rec.instalment_no.strip():
        problems.append('instalment no is required')
    elif len(rec.instalment_no) > 12:
        problems.append('instalment no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreInstalment) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 10:
        problems.append('offshore ref is longer than 10 characters')
    return problems


def check_insured_name(rec: OffshoreInstalment) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_updated_ts(rec: OffshoreInstalment) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_created_ts(rec: OffshoreInstalment) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_reserve_amount(rec: OffshoreInstalment) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_quantity(rec: OffshoreInstalment) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_gross_weight_kg(rec: OffshoreInstalment) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_voyage_ref(rec: OffshoreInstalment) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_contact_email(rec: OffshoreInstalment) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_gross_amount(rec: OffshoreInstalment) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_approved_flag(rec: OffshoreInstalment) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_deductible_amount(rec: OffshoreInstalment) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


