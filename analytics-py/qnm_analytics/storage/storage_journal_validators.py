"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_journal_models import StorageJournal


def check_journal_no(rec: StorageJournal) -> list:
    problems = []
    if not rec.journal_no or not rec.journal_no.strip():
        problems.append('journal no is required')
    elif len(rec.journal_no) > 12:
        problems.append('journal no is longer than 12 characters')
    return problems


def check_storage_ref(rec: StorageJournal) -> list:
    problems = []
    if not rec.storage_ref or not rec.storage_ref.strip():
        problems.append('storage ref is required')
    elif len(rec.storage_ref) > 10:
        problems.append('storage ref is longer than 10 characters')
    return problems


def check_settlement_date(rec: StorageJournal) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_approved_flag(rec: StorageJournal) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_remarks(rec: StorageJournal) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_lien_flag(rec: StorageJournal) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_port_of_loading(rec: StorageJournal) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_gross_amount(rec: StorageJournal) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_cargo_class(rec: StorageJournal) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_insured_name(rec: StorageJournal) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_status_code(rec: StorageJournal) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_surveyor_ref(rec: StorageJournal) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


