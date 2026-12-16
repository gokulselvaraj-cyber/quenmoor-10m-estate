"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_manifest_models import ReinsuranceManifest


def check_manifest_no(rec: ReinsuranceManifest) -> list:
    problems = []
    if not rec.manifest_no or not rec.manifest_no.strip():
        problems.append('manifest no is required')
    elif len(rec.manifest_no) > 12:
        problems.append('manifest no is longer than 12 characters')
    return problems


def check_reinsurance_ref(rec: ReinsuranceManifest) -> list:
    problems = []
    if not rec.reinsurance_ref or not rec.reinsurance_ref.strip():
        problems.append('reinsurance ref is required')
    elif len(rec.reinsurance_ref) > 16:
        problems.append('reinsurance ref is longer than 16 characters')
    return problems


def check_contact_email(rec: ReinsuranceManifest) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_priority(rec: ReinsuranceManifest) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_sum_insured(rec: ReinsuranceManifest) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_settlement_date(rec: ReinsuranceManifest) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_gross_amount(rec: ReinsuranceManifest) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_vessel_name(rec: ReinsuranceManifest) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_cancelled_flag(rec: ReinsuranceManifest) -> list:
    problems = []
    pass  # flags are always valid
    return problems


