"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_limit_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the marine limit rows for one remarks and tidy the column types."""
    query = (
        "SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks "
        "FROM qnm.marine_limit WHERE remarks = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_marine_limit_delta: %d rows', len(frame))
    return frame


def is_marine_limit_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine limit archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_limit_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine limit archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_limit_delta_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the marine limit rows for one broker ref and tidy the column types."""
    query = (
        "SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks "
        "FROM qnm.marine_limit WHERE broker_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_marine_limit_delta_2: %d rows', len(frame))
    return frame


def load_marine_limit_delta_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the marine limit rows for one effective date and tidy the column types."""
    query = (
        "SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks "
        "FROM qnm.marine_limit WHERE effective_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_marine_limit_delta_3: %d rows', len(frame))
    return frame


def load_marine_limit_open(conn, limit_no: str) -> pd.DataFrame:
    """Read the marine limit rows for one limit no and tidy the column types."""
    query = (
        "SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks "
        "FROM qnm.marine_limit WHERE limit_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(limit_no,))
    log.info('load_marine_limit_open: %d rows', len(frame))
    return frame


def load_marine_limit_daily(conn, vessel_name: str) -> pd.DataFrame:
    """Read the marine limit rows for one vessel name and tidy the column types."""
    query = (
        "SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks "
        "FROM qnm.marine_limit WHERE vessel_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_marine_limit_daily: %d rows', len(frame))
    return frame


def load_marine_limit_delta_4(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the marine limit rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks "
        "FROM qnm.marine_limit WHERE cancelled_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_marine_limit_delta_4: %d rows', len(frame))
    return frame


def is_marine_limit_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine limit re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_limit_open_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the marine limit rows for one broker ref and tidy the column types."""
    query = (
        "SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks "
        "FROM qnm.marine_limit WHERE broker_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_marine_limit_open_2: %d rows', len(frame))
    return frame


def load_marine_limit_daily_2(conn, remarks: str) -> pd.DataFrame:
    """Read the marine limit rows for one remarks and tidy the column types."""
    query = (
        "SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks "
        "FROM qnm.marine_limit WHERE remarks = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_marine_limit_daily_2: %d rows', len(frame))
    return frame


def load_marine_limit_daily_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the marine limit rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks "
        "FROM qnm.marine_limit WHERE cancelled_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_marine_limit_daily_3: %d rows', len(frame))
    return frame


def load_marine_limit_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the marine limit rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks "
        "FROM qnm.marine_limit WHERE cancelled_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_marine_limit_period: %d rows', len(frame))
    return frame


def load_marine_limit_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the marine limit rows for one broker ref and tidy the column types."""
    query = (
        "SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks "
        "FROM qnm.marine_limit WHERE broker_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_marine_limit_period_2: %d rows', len(frame))
    return frame


def load_marine_limit_delta_5(conn, country_code: str) -> pd.DataFrame:
    """Read the marine limit rows for one country code and tidy the column types."""
    query = (
        "SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks "
        "FROM qnm.marine_limit WHERE country_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_marine_limit_delta_5: %d rows', len(frame))
    return frame


