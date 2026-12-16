"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_rate_models import OffshoreRate


def check_rate_no(rec: OffshoreRate) -> list:
    problems = []
    if not rec.rate_no or not rec.rate_no.strip():
        problems.append('rate no is required')
    elif len(rec.rate_no) > 12:
        problems.append('rate no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreRate) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 12:
        problems.append('offshore ref is longer than 12 characters')
    return problems


def check_container_count(rec: OffshoreRate) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_surveyor_ref(rec: OffshoreRate) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_priority(rec: OffshoreRate) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_vessel_name(rec: OffshoreRate) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_port_of_loading(rec: OffshoreRate) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_gross_amount(rec: OffshoreRate) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_broker_ref(rec: OffshoreRate) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_effective_date(rec: OffshoreRate) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_insured_name(rec: OffshoreRate) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_treaty_ref(rec: OffshoreRate) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_peril_code(rec: OffshoreRate) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


