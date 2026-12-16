"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_lineslip_delta(conn, lineslip_no: str) -> pd.DataFrame:
    """Read the marine lineslip rows for one lineslip no and tidy the column types."""
    query = (
        "SELECT lineslip_no, marine_ref, line_count, remarks, surveyor_ref, sum_insured "
        "FROM qnm.marine_lineslip WHERE lineslip_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(lineslip_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_lineslip_delta: %d rows', len(frame))
    return frame


def is_marine_lineslip_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine lineslip recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_lineslip_daily(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine lineslip rows for one marine ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, marine_ref, line_count, remarks, surveyor_ref, sum_insured "
        "FROM qnm.marine_lineslip WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_lineslip_daily: %d rows', len(frame))
    return frame


def load_marine_lineslip_delta_2(conn, container_count: int) -> pd.DataFrame:
    """Read the marine lineslip rows for one container count and tidy the column types."""
    query = (
        "SELECT lineslip_no, marine_ref, line_count, remarks, surveyor_ref, sum_insured "
        "FROM qnm.marine_lineslip WHERE container_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_lineslip_delta_2: %d rows', len(frame))
    return frame


def is_marine_lineslip_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine lineslip allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_lineslip_period(conn, lineslip_no: str) -> pd.DataFrame:
    """Read the marine lineslip rows for one lineslip no and tidy the column types."""
    query = (
        "SELECT lineslip_no, marine_ref, line_count, remarks, surveyor_ref, sum_insured "
        "FROM qnm.marine_lineslip WHERE lineslip_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(lineslip_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_lineslip_period: %d rows', len(frame))
    return frame


def load_marine_lineslip_period_2(conn, line_count: int) -> pd.DataFrame:
    """Read the marine lineslip rows for one line count and tidy the column types."""
    query = (
        "SELECT lineslip_no, marine_ref, line_count, remarks, surveyor_ref, sum_insured "
        "FROM qnm.marine_lineslip WHERE line_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_lineslip_period_2: %d rows', len(frame))
    return frame


def is_marine_lineslip_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine lineslip approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_lineslip_daily_2(conn, container_count: int) -> pd.DataFrame:
    """Read the marine lineslip rows for one container count and tidy the column types."""
    query = (
        "SELECT lineslip_no, marine_ref, line_count, remarks, surveyor_ref, sum_insured "
        "FROM qnm.marine_lineslip WHERE container_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_lineslip_daily_2: %d rows', len(frame))
    return frame


def load_marine_lineslip_open(conn, container_count: int) -> pd.DataFrame:
    """Read the marine lineslip rows for one container count and tidy the column types."""
    query = (
        "SELECT lineslip_no, marine_ref, line_count, remarks, surveyor_ref, sum_insured "
        "FROM qnm.marine_lineslip WHERE container_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_lineslip_open: %d rows', len(frame))
    return frame


def load_marine_lineslip_open_2(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine lineslip rows for one marine ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, marine_ref, line_count, remarks, surveyor_ref, sum_insured "
        "FROM qnm.marine_lineslip WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_lineslip_open_2: %d rows', len(frame))
    return frame


def load_marine_lineslip_open_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the marine lineslip rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, marine_ref, line_count, remarks, surveyor_ref, sum_insured "
        "FROM qnm.marine_lineslip WHERE surveyor_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_lineslip_open_3: %d rows', len(frame))
    return frame


