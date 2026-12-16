"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_adjuster_models import MarineAdjuster


def check_adjuster_no(rec: MarineAdjuster) -> list:
    problems = []
    if not rec.adjuster_no or not rec.adjuster_no.strip():
        problems.append('adjuster no is required')
    elif len(rec.adjuster_no) > 12:
        problems.append('adjuster no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineAdjuster) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 16:
        problems.append('marine ref is longer than 16 characters')
    return problems


def check_container_count(rec: MarineAdjuster) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_created_ts(rec: MarineAdjuster) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_treaty_ref(rec: MarineAdjuster) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_surveyor_ref(rec: MarineAdjuster) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_reserve_amount(rec: MarineAdjuster) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_rate_pct(rec: MarineAdjuster) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_priority(rec: MarineAdjuster) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


