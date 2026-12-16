"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_excess_open(conn, line_count: int) -> pd.DataFrame:
    """Read the marine excess rows for one line count and tidy the column types."""
    query = (
        "SELECT excess_no, marine_ref, line_count, settlement_date, port_of_discharge, vessel_name "
        "FROM qnm.marine_excess WHERE line_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_excess_open: %d rows', len(frame))
    return frame


def load_marine_excess_daily(conn, excess_no: str) -> pd.DataFrame:
    """Read the marine excess rows for one excess no and tidy the column types."""
    query = (
        "SELECT excess_no, marine_ref, line_count, settlement_date, port_of_discharge, vessel_name "
        "FROM qnm.marine_excess WHERE excess_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(excess_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_excess_daily: %d rows', len(frame))
    return frame


def load_marine_excess_open_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the marine excess rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT excess_no, marine_ref, line_count, settlement_date, port_of_discharge, vessel_name "
        "FROM qnm.marine_excess WHERE cancelled_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_excess_open_2: %d rows', len(frame))
    return frame


def load_marine_excess_delta(conn, created_by: str) -> pd.DataFrame:
    """Read the marine excess rows for one created by and tidy the column types."""
    query = (
        "SELECT excess_no, marine_ref, line_count, settlement_date, port_of_discharge, vessel_name "
        "FROM qnm.marine_excess WHERE created_by = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_excess_delta: %d rows', len(frame))
    return frame


def is_marine_excess_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine excess archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_excess_delta_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the marine excess rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT excess_no, marine_ref, line_count, settlement_date, port_of_discharge, vessel_name "
        "FROM qnm.marine_excess WHERE reserve_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_excess_delta_2: %d rows', len(frame))
    return frame


def is_marine_excess_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine excess approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


