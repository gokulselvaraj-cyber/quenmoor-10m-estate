"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_premium_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit premium reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_premium_period(conn, status_code: str) -> pd.DataFrame:
    """Read the transit premium rows for one status code and tidy the column types."""
    query = (
        "SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref "
        "FROM qnm.transit_premium WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_premium_period: %d rows', len(frame))
    return frame


def load_transit_premium_open(conn, status_code: str) -> pd.DataFrame:
    """Read the transit premium rows for one status code and tidy the column types."""
    query = (
        "SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref "
        "FROM qnm.transit_premium WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_premium_open: %d rows', len(frame))
    return frame


def load_transit_premium_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the transit premium rows for one country code and tidy the column types."""
    query = (
        "SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref "
        "FROM qnm.transit_premium WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_premium_daily: %d rows', len(frame))
    return frame


def load_transit_premium_daily_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the transit premium rows for one sum insured and tidy the column types."""
    query = (
        "SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref "
        "FROM qnm.transit_premium WHERE sum_insured = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_premium_daily_2: %d rows', len(frame))
    return frame


def load_transit_premium_daily_3(conn, premium_no: str) -> pd.DataFrame:
    """Read the transit premium rows for one premium no and tidy the column types."""
    query = (
        "SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref "
        "FROM qnm.transit_premium WHERE premium_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(premium_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_premium_daily_3: %d rows', len(frame))
    return frame


def load_transit_premium_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the transit premium rows for one broker ref and tidy the column types."""
    query = (
        "SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref "
        "FROM qnm.transit_premium WHERE broker_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_premium_delta: %d rows', len(frame))
    return frame


def load_transit_premium_open_2(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit premium rows for one transit ref and tidy the column types."""
    query = (
        "SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref "
        "FROM qnm.transit_premium WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_premium_open_2: %d rows', len(frame))
    return frame


def load_transit_premium_delta_2(conn, premium_no: str) -> pd.DataFrame:
    """Read the transit premium rows for one premium no and tidy the column types."""
    query = (
        "SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref "
        "FROM qnm.transit_premium WHERE premium_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(premium_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_premium_delta_2: %d rows', len(frame))
    return frame


def is_transit_premium_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit premium loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_premium_period_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit premium rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref "
        "FROM qnm.transit_premium WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_premium_period_2: %d rows', len(frame))
    return frame


def is_transit_premium_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit premium reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_premium_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit premium posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_premium_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit premium screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


