"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_clause_models import HullClause


def check_clause_no(rec: HullClause) -> list:
    problems = []
    if not rec.clause_no or not rec.clause_no.strip():
        problems.append('clause no is required')
    elif len(rec.clause_no) > 12:
        problems.append('clause no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullClause) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 12:
        problems.append('hull ref is longer than 12 characters')
    return problems


def check_deductible_amount(rec: HullClause) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_port_of_loading(rec: HullClause) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_lien_flag(rec: HullClause) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_vessel_name(rec: HullClause) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_tax_amount(rec: HullClause) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_created_by(rec: HullClause) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_updated_ts(rec: HullClause) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_created_by_2(rec: HullClause) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_hull_ref_2(rec: HullClause) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 12:
        problems.append('hull ref is longer than 12 characters')
    return problems


def check_created_by_3(rec: HullClause) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


