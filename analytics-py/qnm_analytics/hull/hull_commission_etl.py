"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_commission_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the hull commission rows for one lien flag and tidy the column types."""
    query = (
        "SELECT commission_no, hull_ref, lien_flag, container_count, line_count, sum_insured "
        "FROM qnm.hull_commission WHERE lien_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_commission_daily: %d rows', len(frame))
    return frame


def load_hull_commission_open(conn, status_code: str) -> pd.DataFrame:
    """Read the hull commission rows for one status code and tidy the column types."""
    query = (
        "SELECT commission_no, hull_ref, lien_flag, container_count, line_count, sum_insured "
        "FROM qnm.hull_commission WHERE status_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_commission_open: %d rows', len(frame))
    return frame


def load_hull_commission_daily_2(conn, line_count: int) -> pd.DataFrame:
    """Read the hull commission rows for one line count and tidy the column types."""
    query = (
        "SELECT commission_no, hull_ref, lien_flag, container_count, line_count, sum_insured "
        "FROM qnm.hull_commission WHERE line_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_commission_daily_2: %d rows', len(frame))
    return frame


def load_hull_commission_delta(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the hull commission rows for one lien flag and tidy the column types."""
    query = (
        "SELECT commission_no, hull_ref, lien_flag, container_count, line_count, sum_insured "
        "FROM qnm.hull_commission WHERE lien_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_commission_delta: %d rows', len(frame))
    return frame


def is_hull_commission_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull commission allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_commission_open_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the hull commission rows for one lien flag and tidy the column types."""
    query = (
        "SELECT commission_no, hull_ref, lien_flag, container_count, line_count, sum_insured "
        "FROM qnm.hull_commission WHERE lien_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_commission_open_2: %d rows', len(frame))
    return frame


def load_hull_commission_open_3(conn, commission_no: str) -> pd.DataFrame:
    """Read the hull commission rows for one commission no and tidy the column types."""
    query = (
        "SELECT commission_no, hull_ref, lien_flag, container_count, line_count, sum_insured "
        "FROM qnm.hull_commission WHERE commission_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(commission_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_commission_open_3: %d rows', len(frame))
    return frame


