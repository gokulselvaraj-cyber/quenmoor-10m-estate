"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_coverage_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the cargo coverage rows for one approved flag and tidy the column types."""
    query = (
        "SELECT coverage_no, cargo_ref, contact_email, vessel_name, container_count, lien_flag "
        "FROM qnm.cargo_coverage WHERE approved_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_cargo_coverage_delta: %d rows', len(frame))
    return frame


def load_cargo_coverage_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the cargo coverage rows for one remarks and tidy the column types."""
    query = (
        "SELECT coverage_no, cargo_ref, contact_email, vessel_name, container_count, lien_flag "
        "FROM qnm.cargo_coverage WHERE remarks = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_cargo_coverage_daily: %d rows', len(frame))
    return frame


def load_cargo_coverage_period(conn, coverage_no: str) -> pd.DataFrame:
    """Read the cargo coverage rows for one coverage no and tidy the column types."""
    query = (
        "SELECT coverage_no, cargo_ref, contact_email, vessel_name, container_count, lien_flag "
        "FROM qnm.cargo_coverage WHERE coverage_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(coverage_no,))
    log.info('load_cargo_coverage_period: %d rows', len(frame))
    return frame


def load_cargo_coverage_delta_2(conn, container_count: int) -> pd.DataFrame:
    """Read the cargo coverage rows for one container count and tidy the column types."""
    query = (
        "SELECT coverage_no, cargo_ref, contact_email, vessel_name, container_count, lien_flag "
        "FROM qnm.cargo_coverage WHERE container_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_cargo_coverage_delta_2: %d rows', len(frame))
    return frame


def is_cargo_coverage_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo coverage reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_coverage_delta_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the cargo coverage rows for one lien flag and tidy the column types."""
    query = (
        "SELECT coverage_no, cargo_ref, contact_email, vessel_name, container_count, lien_flag "
        "FROM qnm.cargo_coverage WHERE lien_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_cargo_coverage_delta_3: %d rows', len(frame))
    return frame


def load_cargo_coverage_open(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the cargo coverage rows for one approved flag and tidy the column types."""
    query = (
        "SELECT coverage_no, cargo_ref, contact_email, vessel_name, container_count, lien_flag "
        "FROM qnm.cargo_coverage WHERE approved_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_cargo_coverage_open: %d rows', len(frame))
    return frame


def load_cargo_coverage_period_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo coverage rows for one contact email and tidy the column types."""
    query = (
        "SELECT coverage_no, cargo_ref, contact_email, vessel_name, container_count, lien_flag "
        "FROM qnm.cargo_coverage WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_cargo_coverage_period_2: %d rows', len(frame))
    return frame


def load_cargo_coverage_open_2(conn, container_count: int) -> pd.DataFrame:
    """Read the cargo coverage rows for one container count and tidy the column types."""
    query = (
        "SELECT coverage_no, cargo_ref, contact_email, vessel_name, container_count, lien_flag "
        "FROM qnm.cargo_coverage WHERE container_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_cargo_coverage_open_2: %d rows', len(frame))
    return frame


def load_cargo_coverage_period_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the cargo coverage rows for one lien flag and tidy the column types."""
    query = (
        "SELECT coverage_no, cargo_ref, contact_email, vessel_name, container_count, lien_flag "
        "FROM qnm.cargo_coverage WHERE lien_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_cargo_coverage_period_3: %d rows', len(frame))
    return frame


