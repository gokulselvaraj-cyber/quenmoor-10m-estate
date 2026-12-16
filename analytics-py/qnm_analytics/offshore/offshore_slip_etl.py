"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_slip_delta(conn, slip_no: str) -> pd.DataFrame:
    """Read the offshore slip rows for one slip no and tidy the column types."""
    query = (
        "SELECT slip_no, offshore_ref, sum_insured, line_count, settlement_date, vessel_name "
        "FROM qnm.offshore_slip WHERE slip_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(slip_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_slip_delta: %d rows', len(frame))
    return frame


def load_offshore_slip_delta_2(conn, container_count: int) -> pd.DataFrame:
    """Read the offshore slip rows for one container count and tidy the column types."""
    query = (
        "SELECT slip_no, offshore_ref, sum_insured, line_count, settlement_date, vessel_name "
        "FROM qnm.offshore_slip WHERE container_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_slip_delta_2: %d rows', len(frame))
    return frame


def load_offshore_slip_period(conn, status_code: str) -> pd.DataFrame:
    """Read the offshore slip rows for one status code and tidy the column types."""
    query = (
        "SELECT slip_no, offshore_ref, sum_insured, line_count, settlement_date, vessel_name "
        "FROM qnm.offshore_slip WHERE status_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_slip_period: %d rows', len(frame))
    return frame


def load_offshore_slip_open(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore slip rows for one line count and tidy the column types."""
    query = (
        "SELECT slip_no, offshore_ref, sum_insured, line_count, settlement_date, vessel_name "
        "FROM qnm.offshore_slip WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_slip_open: %d rows', len(frame))
    return frame


def is_offshore_slip_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore slip archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_slip_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore slip reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_slip_period_2(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore slip rows for one line count and tidy the column types."""
    query = (
        "SELECT slip_no, offshore_ref, sum_insured, line_count, settlement_date, vessel_name "
        "FROM qnm.offshore_slip WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_slip_period_2: %d rows', len(frame))
    return frame


def load_offshore_slip_daily(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore slip rows for one line count and tidy the column types."""
    query = (
        "SELECT slip_no, offshore_ref, sum_insured, line_count, settlement_date, vessel_name "
        "FROM qnm.offshore_slip WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_slip_daily: %d rows', len(frame))
    return frame


