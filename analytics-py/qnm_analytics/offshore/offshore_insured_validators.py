"""validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_insured_models import OffshoreInsured


def check_insured_no(rec: OffshoreInsured) -> list:
    problems = []
    if not rec.insured_no or not rec.insured_no.strip():
        problems.append('insured no is required')
    elif len(rec.insured_no) > 12:
        problems.append('insured no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreInsured) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 16:
        problems.append('offshore ref is longer than 16 characters')
    return problems


def check_sum_insured(rec: OffshoreInsured) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_container_count(rec: OffshoreInsured) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_contact_email(rec: OffshoreInsured) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_reserve_amount(rec: OffshoreInsured) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_country_code(rec: OffshoreInsured) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_approved_flag(rec: OffshoreInsured) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_cargo_class(rec: OffshoreInsured) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_effective_date(rec: OffshoreInsured) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_created_by(rec: OffshoreInsured) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_quantity(rec: OffshoreInsured) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_reserve_amount_2(rec: OffshoreInsured) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


