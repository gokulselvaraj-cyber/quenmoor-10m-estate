"""validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_surveyor_models import LiabilitySurveyor


def check_surveyor_no(rec: LiabilitySurveyor) -> list:
    problems = []
    if not rec.surveyor_no or not rec.surveyor_no.strip():
        problems.append('surveyor no is required')
    elif len(rec.surveyor_no) > 12:
        problems.append('surveyor no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilitySurveyor) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 10:
        problems.append('liability ref is longer than 10 characters')
    return problems


def check_approved_flag(rec: LiabilitySurveyor) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_reserve_amount(rec: LiabilitySurveyor) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_surveyor_ref(rec: LiabilitySurveyor) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_vessel_name(rec: LiabilitySurveyor) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_voyage_ref(rec: LiabilitySurveyor) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_remarks(rec: LiabilitySurveyor) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_container_count(rec: LiabilitySurveyor) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


