"""validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_coverage_models import TransitCoverage


def check_coverage_no(rec: TransitCoverage) -> list:
    problems = []
    if not rec.coverage_no or not rec.coverage_no.strip():
        problems.append('coverage no is required')
    elif len(rec.coverage_no) > 12:
        problems.append('coverage no is longer than 12 characters')
    return problems


def check_transit_ref(rec: TransitCoverage) -> list:
    problems = []
    if not rec.transit_ref or not rec.transit_ref.strip():
        problems.append('transit ref is required')
    elif len(rec.transit_ref) > 16:
        problems.append('transit ref is longer than 16 characters')
    return problems


def check_priority(rec: TransitCoverage) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_gross_weight_kg(rec: TransitCoverage) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_expiry_date(rec: TransitCoverage) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_vessel_name(rec: TransitCoverage) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_reserve_amount(rec: TransitCoverage) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_surveyor_ref(rec: TransitCoverage) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_contact_email(rec: TransitCoverage) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_treaty_ref(rec: TransitCoverage) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_reserve_amount_2(rec: TransitCoverage) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_priority_2(rec: TransitCoverage) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_treaty_ref_2(rec: TransitCoverage) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


