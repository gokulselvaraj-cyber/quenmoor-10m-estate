"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_cession_open(conn, cession_no: str) -> pd.DataFrame:
    """Read the reinsurance cession rows for one cession no and tidy the column types."""
    query = (
        "SELECT cession_no, reinsurance_ref, country_code, contact_email, port_of_discharge, status_code "
        "FROM qnm.reinsurance_cession WHERE cession_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cession_no,))
    log.info('load_reinsurance_cession_open: %d rows', len(frame))
    return frame


def load_reinsurance_cession_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance cession rows for one created ts and tidy the column types."""
    query = (
        "SELECT cession_no, reinsurance_ref, country_code, contact_email, port_of_discharge, status_code "
        "FROM qnm.reinsurance_cession WHERE created_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_reinsurance_cession_delta: %d rows', len(frame))
    return frame


def is_reinsurance_cession_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance cession reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_cession_delta_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance cession rows for one created ts and tidy the column types."""
    query = (
        "SELECT cession_no, reinsurance_ref, country_code, contact_email, port_of_discharge, status_code "
        "FROM qnm.reinsurance_cession WHERE created_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_reinsurance_cession_delta_2: %d rows', len(frame))
    return frame


def load_reinsurance_cession_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance cession rows for one contact email and tidy the column types."""
    query = (
        "SELECT cession_no, reinsurance_ref, country_code, contact_email, port_of_discharge, status_code "
        "FROM qnm.reinsurance_cession WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_reinsurance_cession_period: %d rows', len(frame))
    return frame


def load_reinsurance_cession_period_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance cession rows for one contact email and tidy the column types."""
    query = (
        "SELECT cession_no, reinsurance_ref, country_code, contact_email, port_of_discharge, status_code "
        "FROM qnm.reinsurance_cession WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_reinsurance_cession_period_2: %d rows', len(frame))
    return frame


def is_reinsurance_cession_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance cession validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_cession_period_3(conn, line_count: int) -> pd.DataFrame:
    """Read the reinsurance cession rows for one line count and tidy the column types."""
    query = (
        "SELECT cession_no, reinsurance_ref, country_code, contact_email, port_of_discharge, status_code "
        "FROM qnm.reinsurance_cession WHERE line_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_reinsurance_cession_period_3: %d rows', len(frame))
    return frame


