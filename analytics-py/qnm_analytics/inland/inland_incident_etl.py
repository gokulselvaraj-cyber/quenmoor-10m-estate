"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_incident_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland incident validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_incident_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the inland incident rows for one updated ts and tidy the column types."""
    query = (
        "SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code "
        "FROM qnm.inland_incident WHERE updated_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_incident_open: %d rows', len(frame))
    return frame


def load_inland_incident_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland incident rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code "
        "FROM qnm.inland_incident WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_incident_daily: %d rows', len(frame))
    return frame


def load_inland_incident_open_2(conn, created_by: str) -> pd.DataFrame:
    """Read the inland incident rows for one created by and tidy the column types."""
    query = (
        "SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code "
        "FROM qnm.inland_incident WHERE created_by = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_incident_open_2: %d rows', len(frame))
    return frame


def load_inland_incident_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the inland incident rows for one status code and tidy the column types."""
    query = (
        "SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code "
        "FROM qnm.inland_incident WHERE status_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_incident_delta: %d rows', len(frame))
    return frame


def load_inland_incident_daily_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the inland incident rows for one updated ts and tidy the column types."""
    query = (
        "SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code "
        "FROM qnm.inland_incident WHERE updated_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_incident_daily_2: %d rows', len(frame))
    return frame


def is_inland_incident_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland incident extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_incident_delta_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the inland incident rows for one settlement date and tidy the column types."""
    query = (
        "SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code "
        "FROM qnm.inland_incident WHERE settlement_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_incident_delta_2: %d rows', len(frame))
    return frame


def load_inland_incident_delta_3(conn, incident_no: str) -> pd.DataFrame:
    """Read the inland incident rows for one incident no and tidy the column types."""
    query = (
        "SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code "
        "FROM qnm.inland_incident WHERE incident_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(incident_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_incident_delta_3: %d rows', len(frame))
    return frame


def is_inland_incident_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland incident re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_incident_daily_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the inland incident rows for one settlement date and tidy the column types."""
    query = (
        "SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code "
        "FROM qnm.inland_incident WHERE settlement_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_incident_daily_3: %d rows', len(frame))
    return frame


def load_inland_incident_delta_4(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the inland incident rows for one updated ts and tidy the column types."""
    query = (
        "SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code "
        "FROM qnm.inland_incident WHERE updated_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_incident_delta_4: %d rows', len(frame))
    return frame


def load_inland_incident_open_3(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland incident rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT incident_no, inland_ref, updated_ts, country_code, port_of_loading, status_code "
        "FROM qnm.inland_incident WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_incident_open_3: %d rows', len(frame))
    return frame


