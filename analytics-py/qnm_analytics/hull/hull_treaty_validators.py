"""validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_treaty_models import HullTreaty


def check_treaty_no(rec: HullTreaty) -> list:
    problems = []
    if not rec.treaty_no or not rec.treaty_no.strip():
        problems.append('treaty no is required')
    elif len(rec.treaty_no) > 12:
        problems.append('treaty no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullTreaty) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 10:
        problems.append('hull ref is longer than 10 characters')
    return problems


def check_sum_insured(rec: HullTreaty) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_settlement_date(rec: HullTreaty) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_peril_code(rec: HullTreaty) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_port_of_loading(rec: HullTreaty) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_insured_name(rec: HullTreaty) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_reserve_amount(rec: HullTreaty) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_container_count(rec: HullTreaty) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_approved_flag(rec: HullTreaty) -> list:
    problems = []
    pass  # flags are always valid
    return problems


