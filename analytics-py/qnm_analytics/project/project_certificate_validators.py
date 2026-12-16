"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_certificate_models import ProjectCertificate


def check_certificate_no(rec: ProjectCertificate) -> list:
    problems = []
    if not rec.certificate_no or not rec.certificate_no.strip():
        problems.append('certificate no is required')
    elif len(rec.certificate_no) > 12:
        problems.append('certificate no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectCertificate) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 12:
        problems.append('project ref is longer than 12 characters')
    return problems


def check_updated_ts(rec: ProjectCertificate) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_port_of_loading(rec: ProjectCertificate) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_priority(rec: ProjectCertificate) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_approved_flag(rec: ProjectCertificate) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_cargo_class(rec: ProjectCertificate) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_settlement_date(rec: ProjectCertificate) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_container_count(rec: ProjectCertificate) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_currency_code(rec: ProjectCertificate) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_rate_pct(rec: ProjectCertificate) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_gross_weight_kg(rec: ProjectCertificate) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_country_code(rec: ProjectCertificate) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


