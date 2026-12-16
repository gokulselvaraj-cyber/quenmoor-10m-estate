"""validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_accumulation_models import MarineAccumulation


def check_accumulation_no(rec: MarineAccumulation) -> list:
    problems = []
    if not rec.accumulation_no or not rec.accumulation_no.strip():
        problems.append('accumulation no is required')
    elif len(rec.accumulation_no) > 12:
        problems.append('accumulation no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineAccumulation) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 12:
        problems.append('marine ref is longer than 12 characters')
    return problems


def check_settlement_date(rec: MarineAccumulation) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_updated_ts(rec: MarineAccumulation) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_country_code(rec: MarineAccumulation) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_deductible_amount(rec: MarineAccumulation) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_contact_email(rec: MarineAccumulation) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_surveyor_ref(rec: MarineAccumulation) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_vessel_name(rec: MarineAccumulation) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_insured_name(rec: MarineAccumulation) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_tax_amount(rec: MarineAccumulation) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_created_by(rec: MarineAccumulation) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_peril_code(rec: MarineAccumulation) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_settlement_date_2(rec: MarineAccumulation) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_accumulation_no_2(rec: MarineAccumulation) -> list:
    problems = []
    if not rec.accumulation_no or not rec.accumulation_no.strip():
        problems.append('accumulation no is required')
    elif len(rec.accumulation_no) > 12:
        problems.append('accumulation no is longer than 12 characters')
    return problems


def check_accumulation_no_3(rec: MarineAccumulation) -> list:
    problems = []
    if not rec.accumulation_no or not rec.accumulation_no.strip():
        problems.append('accumulation no is required')
    elif len(rec.accumulation_no) > 12:
        problems.append('accumulation no is longer than 12 characters')
    return problems


def is_marine_accumulation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine accumulation screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_updated_ts_2(rec: MarineAccumulation) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_tax_amount_2(rec: MarineAccumulation) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


