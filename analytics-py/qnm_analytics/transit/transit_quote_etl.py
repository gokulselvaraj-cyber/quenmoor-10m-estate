"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_quote_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit quote reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_quote_period(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the transit quote rows for one created ts and tidy the column types."""
    query = (
        "SELECT quote_no, transit_ref, created_ts, status_code, peril_code, sum_insured "
        "FROM qnm.transit_quote WHERE created_ts = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_quote_period: %d rows', len(frame))
    return frame


def is_transit_quote_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit quote reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_quote_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit quote screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_quote_delta(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the transit quote rows for one sum insured and tidy the column types."""
    query = (
        "SELECT quote_no, transit_ref, created_ts, status_code, peril_code, sum_insured "
        "FROM qnm.transit_quote WHERE sum_insured = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_quote_delta: %d rows', len(frame))
    return frame


def load_transit_quote_delta_2(conn, country_code: str) -> pd.DataFrame:
    """Read the transit quote rows for one country code and tidy the column types."""
    query = (
        "SELECT quote_no, transit_ref, created_ts, status_code, peril_code, sum_insured "
        "FROM qnm.transit_quote WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_quote_delta_2: %d rows', len(frame))
    return frame


def is_transit_quote_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit quote flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_quote_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit quote screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_quote_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit quote approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_quote_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit quote posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_quote_period_2(conn, status_code: str) -> pd.DataFrame:
    """Read the transit quote rows for one status code and tidy the column types."""
    query = (
        "SELECT quote_no, transit_ref, created_ts, status_code, peril_code, sum_insured "
        "FROM qnm.transit_quote WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_quote_period_2: %d rows', len(frame))
    return frame


