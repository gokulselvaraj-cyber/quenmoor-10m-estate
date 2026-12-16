"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_container_models import InlandContainer


def check_container_no(rec: InlandContainer) -> list:
    problems = []
    if not rec.container_no or not rec.container_no.strip():
        problems.append('container no is required')
    elif len(rec.container_no) > 12:
        problems.append('container no is longer than 12 characters')
    return problems


def check_inland_ref(rec: InlandContainer) -> list:
    problems = []
    if not rec.inland_ref or not rec.inland_ref.strip():
        problems.append('inland ref is required')
    elif len(rec.inland_ref) > 10:
        problems.append('inland ref is longer than 10 characters')
    return problems


def check_voyage_ref(rec: InlandContainer) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_deductible_amount(rec: InlandContainer) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_cargo_class(rec: InlandContainer) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_gross_amount(rec: InlandContainer) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_created_ts(rec: InlandContainer) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_priority(rec: InlandContainer) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_cancelled_flag(rec: InlandContainer) -> list:
    problems = []
    pass  # flags are always valid
    return problems


