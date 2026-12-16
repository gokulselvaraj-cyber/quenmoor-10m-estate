"""validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_certificate_models import MarineCertificate


def check_certificate_no(rec: MarineCertificate) -> list:
    problems = []
    if not rec.certificate_no or not rec.certificate_no.strip():
        problems.append('certificate no is required')
    elif len(rec.certificate_no) > 12:
        problems.append('certificate no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineCertificate) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 10:
        problems.append('marine ref is longer than 10 characters')
    return problems


def check_remarks(rec: MarineCertificate) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_expiry_date(rec: MarineCertificate) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_gross_weight_kg(rec: MarineCertificate) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_lien_flag(rec: MarineCertificate) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_surveyor_ref(rec: MarineCertificate) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_tax_amount(rec: MarineCertificate) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_insured_name(rec: MarineCertificate) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_settlement_date(rec: MarineCertificate) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_lien_flag_2(rec: MarineCertificate) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_weight_kg_2(rec: MarineCertificate) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_surveyor_ref_2(rec: MarineCertificate) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


