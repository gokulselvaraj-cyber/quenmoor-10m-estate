"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_slip_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the hull slip rows for one gross amount and tidy the column types."""
    query = (
        "SELECT slip_no, hull_ref, peril_code, line_count, approved_flag, container_count "
        "FROM qnm.hull_slip WHERE gross_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_hull_slip_delta: %d rows', len(frame))
    return frame


def load_hull_slip_period(conn, slip_no: str) -> pd.DataFrame:
    """Read the hull slip rows for one slip no and tidy the column types."""
    query = (
        "SELECT slip_no, hull_ref, peril_code, line_count, approved_flag, container_count "
        "FROM qnm.hull_slip WHERE slip_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(slip_no,))
    log.info('load_hull_slip_period: %d rows', len(frame))
    return frame


def load_hull_slip_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the hull slip rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT slip_no, hull_ref, peril_code, line_count, approved_flag, container_count "
        "FROM qnm.hull_slip WHERE gross_weight_kg = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    log.info('load_hull_slip_open: %d rows', len(frame))
    return frame


def load_hull_slip_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the hull slip rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT slip_no, hull_ref, peril_code, line_count, approved_flag, container_count "
        "FROM qnm.hull_slip WHERE gross_weight_kg = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    log.info('load_hull_slip_open_2: %d rows', len(frame))
    return frame


def load_hull_slip_period_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the hull slip rows for one peril code and tidy the column types."""
    query = (
        "SELECT slip_no, hull_ref, peril_code, line_count, approved_flag, container_count "
        "FROM qnm.hull_slip WHERE peril_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_hull_slip_period_2: %d rows', len(frame))
    return frame


def load_hull_slip_open_3(conn, line_count: int) -> pd.DataFrame:
    """Read the hull slip rows for one line count and tidy the column types."""
    query = (
        "SELECT slip_no, hull_ref, peril_code, line_count, approved_flag, container_count "
        "FROM qnm.hull_slip WHERE line_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_hull_slip_open_3: %d rows', len(frame))
    return frame


def is_hull_slip_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull slip loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


