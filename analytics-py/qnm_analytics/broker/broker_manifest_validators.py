"""validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_manifest_models import BrokerManifest


def check_manifest_no(rec: BrokerManifest) -> list:
    problems = []
    if not rec.manifest_no or not rec.manifest_no.strip():
        problems.append('manifest no is required')
    elif len(rec.manifest_no) > 12:
        problems.append('manifest no is longer than 12 characters')
    return problems


def check_broker_ref(rec: BrokerManifest) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 12:
        problems.append('broker ref is longer than 12 characters')
    return problems


def check_gross_weight_kg(rec: BrokerManifest) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_voyage_ref(rec: BrokerManifest) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_cancelled_flag(rec: BrokerManifest) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_rate_pct(rec: BrokerManifest) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_container_count(rec: BrokerManifest) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_peril_code(rec: BrokerManifest) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_lien_flag(rec: BrokerManifest) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_contact_email(rec: BrokerManifest) -> list:
    problems = []
    if not rec.contact_email or not rec.contact_email.strip():
        problems.append('contact email is required')
    elif len(rec.contact_email) > 80:
        problems.append('contact email is longer than 80 characters')
    return problems


def check_port_of_loading(rec: BrokerManifest) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


