"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_renewal_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage renewal reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_renewal_period(conn, renewal_no: str) -> pd.DataFrame:
    """Read the storage renewal rows for one renewal no and tidy the column types."""
    query = (
        "SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref "
        "FROM qnm.storage_renewal WHERE renewal_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(renewal_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_renewal_period: %d rows', len(frame))
    return frame


def load_storage_renewal_period_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the storage renewal rows for one cargo class and tidy the column types."""
    query = (
        "SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref "
        "FROM qnm.storage_renewal WHERE cargo_class = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_renewal_period_2: %d rows', len(frame))
    return frame


def load_storage_renewal_open(conn, country_code: str) -> pd.DataFrame:
    """Read the storage renewal rows for one country code and tidy the column types."""
    query = (
        "SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref "
        "FROM qnm.storage_renewal WHERE country_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_renewal_open: %d rows', len(frame))
    return frame


def load_storage_renewal_period_3(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the storage renewal rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref "
        "FROM qnm.storage_renewal WHERE deductible_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_renewal_period_3: %d rows', len(frame))
    return frame


def is_storage_renewal_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage renewal approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_renewal_period_4(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the storage renewal rows for one rate pct and tidy the column types."""
    query = (
        "SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref "
        "FROM qnm.storage_renewal WHERE rate_pct = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_renewal_period_4: %d rows', len(frame))
    return frame


def is_storage_renewal_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage renewal screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_renewal_delta(conn, renewal_no: str) -> pd.DataFrame:
    """Read the storage renewal rows for one renewal no and tidy the column types."""
    query = (
        "SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref "
        "FROM qnm.storage_renewal WHERE renewal_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(renewal_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_renewal_delta: %d rows', len(frame))
    return frame


def load_storage_renewal_delta_2(conn, line_count: int) -> pd.DataFrame:
    """Read the storage renewal rows for one line count and tidy the column types."""
    query = (
        "SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref "
        "FROM qnm.storage_renewal WHERE line_count = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_renewal_delta_2: %d rows', len(frame))
    return frame


def load_storage_renewal_delta_3(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the storage renewal rows for one port of loading and tidy the column types."""
    query = (
        "SELECT renewal_no, storage_ref, port_of_loading, container_count, updated_ts, voyage_ref "
        "FROM qnm.storage_renewal WHERE port_of_loading = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_renewal_delta_3: %d rows', len(frame))
    return frame


def is_storage_renewal_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage renewal archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_renewal_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage renewal posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


