"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_lineslip_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability lineslip validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_lineslip_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability lineslip re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_lineslip_delta(conn, lineslip_no: str) -> pd.DataFrame:
    """Read the liability lineslip rows for one lineslip no and tidy the column types."""
    query = (
        "SELECT lineslip_no, liability_ref, insured_name, status_code, country_code, peril_code "
        "FROM qnm.liability_lineslip WHERE lineslip_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lineslip_no,))
    log.info('load_liability_lineslip_delta: %d rows', len(frame))
    return frame


def is_liability_lineslip_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability lineslip enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_lineslip_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability lineslip reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_lineslip_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability lineslip approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_lineslip_delta_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the liability lineslip rows for one cargo class and tidy the column types."""
    query = (
        "SELECT lineslip_no, liability_ref, insured_name, status_code, country_code, peril_code "
        "FROM qnm.liability_lineslip WHERE cargo_class = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_liability_lineslip_delta_2: %d rows', len(frame))
    return frame


def load_liability_lineslip_period(conn, lineslip_no: str) -> pd.DataFrame:
    """Read the liability lineslip rows for one lineslip no and tidy the column types."""
    query = (
        "SELECT lineslip_no, liability_ref, insured_name, status_code, country_code, peril_code "
        "FROM qnm.liability_lineslip WHERE lineslip_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lineslip_no,))
    log.info('load_liability_lineslip_period: %d rows', len(frame))
    return frame


def load_liability_lineslip_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the liability lineslip rows for one country code and tidy the column types."""
    query = (
        "SELECT lineslip_no, liability_ref, insured_name, status_code, country_code, peril_code "
        "FROM qnm.liability_lineslip WHERE country_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_liability_lineslip_daily: %d rows', len(frame))
    return frame


def load_liability_lineslip_open(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability lineslip rows for one rate pct and tidy the column types."""
    query = (
        "SELECT lineslip_no, liability_ref, insured_name, status_code, country_code, peril_code "
        "FROM qnm.liability_lineslip WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_liability_lineslip_open: %d rows', len(frame))
    return frame


def load_liability_lineslip_delta_3(conn, lineslip_no: str) -> pd.DataFrame:
    """Read the liability lineslip rows for one lineslip no and tidy the column types."""
    query = (
        "SELECT lineslip_no, liability_ref, insured_name, status_code, country_code, peril_code "
        "FROM qnm.liability_lineslip WHERE lineslip_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lineslip_no,))
    log.info('load_liability_lineslip_delta_3: %d rows', len(frame))
    return frame


def is_liability_lineslip_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability lineslip reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


