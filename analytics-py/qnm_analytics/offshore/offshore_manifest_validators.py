"""validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_manifest_models import OffshoreManifest


def check_manifest_no(rec: OffshoreManifest) -> list:
    problems = []
    if not rec.manifest_no or not rec.manifest_no.strip():
        problems.append('manifest no is required')
    elif len(rec.manifest_no) > 12:
        problems.append('manifest no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreManifest) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 16:
        problems.append('offshore ref is longer than 16 characters')
    return problems


def check_surveyor_ref(rec: OffshoreManifest) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_lien_flag(rec: OffshoreManifest) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_gross_amount(rec: OffshoreManifest) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_status_code(rec: OffshoreManifest) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_net_amount(rec: OffshoreManifest) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_expiry_date(rec: OffshoreManifest) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_country_code(rec: OffshoreManifest) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_voyage_ref(rec: OffshoreManifest) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_port_of_discharge(rec: OffshoreManifest) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_gross_weight_kg(rec: OffshoreManifest) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_offshore_ref_2(rec: OffshoreManifest) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 16:
        problems.append('offshore ref is longer than 16 characters')
    return problems


def is_offshore_manifest_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore manifest re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_lien_flag_2(rec: OffshoreManifest) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_offshore_manifest_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore manifest extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_manifest_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore manifest reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_surveyor_ref_2(rec: OffshoreManifest) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


