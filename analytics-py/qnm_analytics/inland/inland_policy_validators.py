"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_policy_models import InlandPolicy


def check_policy_no(rec: InlandPolicy) -> list:
    problems = []
    if not rec.policy_no or not rec.policy_no.strip():
        problems.append('policy no is required')
    elif len(rec.policy_no) > 12:
        problems.append('policy no is longer than 12 characters')
    return problems


def check_inland_ref(rec: InlandPolicy) -> list:
    problems = []
    if not rec.inland_ref or not rec.inland_ref.strip():
        problems.append('inland ref is required')
    elif len(rec.inland_ref) > 10:
        problems.append('inland ref is longer than 10 characters')
    return problems


def check_peril_code(rec: InlandPolicy) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_treaty_ref(rec: InlandPolicy) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_created_by(rec: InlandPolicy) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_surveyor_ref(rec: InlandPolicy) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_quantity(rec: InlandPolicy) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_deductible_amount(rec: InlandPolicy) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_cargo_class(rec: InlandPolicy) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


