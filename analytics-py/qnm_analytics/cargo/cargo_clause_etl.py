"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_clause_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the cargo clause rows for one lien flag and tidy the column types."""
    query = (
        "SELECT clause_no, cargo_ref, peril_code, voyage_ref, surveyor_ref, status_code "
        "FROM qnm.cargo_clause WHERE lien_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_cargo_clause_open: %d rows', len(frame))
    return frame


def is_cargo_clause_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo clause validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_clause_period(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the cargo clause rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT clause_no, cargo_ref, peril_code, voyage_ref, surveyor_ref, status_code "
        "FROM qnm.cargo_clause WHERE voyage_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_cargo_clause_period: %d rows', len(frame))
    return frame


def is_cargo_clause_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo clause screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_clause_delta(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo clause rows for one contact email and tidy the column types."""
    query = (
        "SELECT clause_no, cargo_ref, peril_code, voyage_ref, surveyor_ref, status_code "
        "FROM qnm.cargo_clause WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_cargo_clause_delta: %d rows', len(frame))
    return frame


def is_cargo_clause_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo clause posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_clause_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo clause extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_clause_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo clause re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_clause_delta_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the cargo clause rows for one created ts and tidy the column types."""
    query = (
        "SELECT clause_no, cargo_ref, peril_code, voyage_ref, surveyor_ref, status_code "
        "FROM qnm.cargo_clause WHERE created_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_cargo_clause_delta_2: %d rows', len(frame))
    return frame


def load_cargo_clause_period_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo clause rows for one insured name and tidy the column types."""
    query = (
        "SELECT clause_no, cargo_ref, peril_code, voyage_ref, surveyor_ref, status_code "
        "FROM qnm.cargo_clause WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_cargo_clause_period_2: %d rows', len(frame))
    return frame


def load_cargo_clause_period_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo clause rows for one contact email and tidy the column types."""
    query = (
        "SELECT clause_no, cargo_ref, peril_code, voyage_ref, surveyor_ref, status_code "
        "FROM qnm.cargo_clause WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_cargo_clause_period_3: %d rows', len(frame))
    return frame


def load_cargo_clause_period_4(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the cargo clause rows for one created ts and tidy the column types."""
    query = (
        "SELECT clause_no, cargo_ref, peril_code, voyage_ref, surveyor_ref, status_code "
        "FROM qnm.cargo_clause WHERE created_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_cargo_clause_period_4: %d rows', len(frame))
    return frame


def load_cargo_clause_delta_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the cargo clause rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT clause_no, cargo_ref, peril_code, voyage_ref, surveyor_ref, status_code "
        "FROM qnm.cargo_clause WHERE voyage_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_cargo_clause_delta_3: %d rows', len(frame))
    return frame


def load_cargo_clause_delta_4(conn, status_code: str) -> pd.DataFrame:
    """Read the cargo clause rows for one status code and tidy the column types."""
    query = (
        "SELECT clause_no, cargo_ref, peril_code, voyage_ref, surveyor_ref, status_code "
        "FROM qnm.cargo_clause WHERE status_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_cargo_clause_delta_4: %d rows', len(frame))
    return frame


def is_cargo_clause_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo clause reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


