"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_rate_daily(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the liability rate rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email "
        "FROM qnm.liability_rate WHERE gross_weight_kg = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    log.info('load_liability_rate_daily: %d rows', len(frame))
    return frame


def load_liability_rate_period(conn, container_count: int) -> pd.DataFrame:
    """Read the liability rate rows for one container count and tidy the column types."""
    query = (
        "SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email "
        "FROM qnm.liability_rate WHERE container_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_liability_rate_period: %d rows', len(frame))
    return frame


def load_liability_rate_delta(conn, vessel_name: str) -> pd.DataFrame:
    """Read the liability rate rows for one vessel name and tidy the column types."""
    query = (
        "SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email "
        "FROM qnm.liability_rate WHERE vessel_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_liability_rate_delta: %d rows', len(frame))
    return frame


def load_liability_rate_delta_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability rate rows for one port of loading and tidy the column types."""
    query = (
        "SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email "
        "FROM qnm.liability_rate WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_liability_rate_delta_2: %d rows', len(frame))
    return frame


def load_liability_rate_period_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the liability rate rows for one currency code and tidy the column types."""
    query = (
        "SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email "
        "FROM qnm.liability_rate WHERE currency_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_liability_rate_period_2: %d rows', len(frame))
    return frame


def is_liability_rate_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability rate extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_rate_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the liability rate rows for one updated ts and tidy the column types."""
    query = (
        "SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email "
        "FROM qnm.liability_rate WHERE updated_ts = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    log.info('load_liability_rate_open: %d rows', len(frame))
    return frame


def load_liability_rate_daily_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability rate rows for one rate pct and tidy the column types."""
    query = (
        "SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email "
        "FROM qnm.liability_rate WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_liability_rate_daily_2: %d rows', len(frame))
    return frame


def load_liability_rate_open_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the liability rate rows for one vessel name and tidy the column types."""
    query = (
        "SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email "
        "FROM qnm.liability_rate WHERE vessel_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_liability_rate_open_2: %d rows', len(frame))
    return frame


def load_liability_rate_delta_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability rate rows for one contact email and tidy the column types."""
    query = (
        "SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email "
        "FROM qnm.liability_rate WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_liability_rate_delta_3: %d rows', len(frame))
    return frame


def is_liability_rate_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability rate flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_rate_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability rate allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_rate_delta_4(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability rate rows for one contact email and tidy the column types."""
    query = (
        "SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email "
        "FROM qnm.liability_rate WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_liability_rate_delta_4: %d rows', len(frame))
    return frame


