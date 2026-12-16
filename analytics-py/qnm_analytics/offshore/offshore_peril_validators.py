"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_peril_models import OffshorePeril


def check_peril_no(rec: OffshorePeril) -> list:
    problems = []
    if not rec.peril_no or not rec.peril_no.strip():
        problems.append('peril no is required')
    elif len(rec.peril_no) > 12:
        problems.append('peril no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshorePeril) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 12:
        problems.append('offshore ref is longer than 12 characters')
    return problems


def check_surveyor_ref(rec: OffshorePeril) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_container_count(rec: OffshorePeril) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_port_of_loading(rec: OffshorePeril) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_gross_weight_kg(rec: OffshorePeril) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_sum_insured(rec: OffshorePeril) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_net_amount(rec: OffshorePeril) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_cancelled_flag(rec: OffshorePeril) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_reserve_amount(rec: OffshorePeril) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_approved_flag(rec: OffshorePeril) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_effective_date(rec: OffshorePeril) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_updated_ts(rec: OffshorePeril) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_settlement_date(rec: OffshorePeril) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_updated_ts_2(rec: OffshorePeril) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_surveyor_ref_2(rec: OffshorePeril) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_peril_no_2(rec: OffshorePeril) -> list:
    problems = []
    if not rec.peril_no or not rec.peril_no.strip():
        problems.append('peril no is required')
    elif len(rec.peril_no) > 12:
        problems.append('peril no is longer than 12 characters')
    return problems


