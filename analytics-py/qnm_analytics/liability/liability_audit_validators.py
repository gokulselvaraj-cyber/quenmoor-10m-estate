"""validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_audit_models import LiabilityAudit


def check_audit_no(rec: LiabilityAudit) -> list:
    problems = []
    if not rec.audit_no or not rec.audit_no.strip():
        problems.append('audit no is required')
    elif len(rec.audit_no) > 12:
        problems.append('audit no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityAudit) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 16:
        problems.append('liability ref is longer than 16 characters')
    return problems


def check_cargo_class(rec: LiabilityAudit) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_treaty_ref(rec: LiabilityAudit) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_expiry_date(rec: LiabilityAudit) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_country_code(rec: LiabilityAudit) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_settlement_date(rec: LiabilityAudit) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_contact_email(rec: LiabilityAudit) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_reserve_amount(rec: LiabilityAudit) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


