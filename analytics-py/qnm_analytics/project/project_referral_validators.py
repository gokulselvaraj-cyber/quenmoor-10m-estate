"""validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_referral_models import ProjectReferral


def check_referral_no(rec: ProjectReferral) -> list:
    problems = []
    if not rec.referral_no or not rec.referral_no.strip():
        problems.append('referral no is required')
    elif len(rec.referral_no) > 12:
        problems.append('referral no is longer than 12 characters')
    return problems


def check_project_ref(rec: ProjectReferral) -> list:
    problems = []
    if not rec.project_ref or not rec.project_ref.strip():
        problems.append('project ref is required')
    elif len(rec.project_ref) > 16:
        problems.append('project ref is longer than 16 characters')
    return problems


def check_surveyor_ref(rec: ProjectReferral) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_treaty_ref(rec: ProjectReferral) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_port_of_loading(rec: ProjectReferral) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_created_by(rec: ProjectReferral) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_lien_flag(rec: ProjectReferral) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_broker_ref(rec: ProjectReferral) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_created_ts(rec: ProjectReferral) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


