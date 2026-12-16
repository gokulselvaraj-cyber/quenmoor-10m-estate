"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_clause_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine clause screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_clause_period(conn, clause_no: str) -> pd.DataFrame:
    """Read the marine clause rows for one clause no and tidy the column types."""
    query = (
        "SELECT clause_no, marine_ref, port_of_loading, created_ts, net_amount, treaty_ref "
        "FROM qnm.marine_clause WHERE clause_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(clause_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_clause_period: %d rows', len(frame))
    return frame


def is_marine_clause_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine clause flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_clause_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the marine clause rows for one created by and tidy the column types."""
    query = (
        "SELECT clause_no, marine_ref, port_of_loading, created_ts, net_amount, treaty_ref "
        "FROM qnm.marine_clause WHERE created_by = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_clause_period_2: %d rows', len(frame))
    return frame


def load_marine_clause_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the marine clause rows for one created by and tidy the column types."""
    query = (
        "SELECT clause_no, marine_ref, port_of_loading, created_ts, net_amount, treaty_ref "
        "FROM qnm.marine_clause WHERE created_by = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_clause_daily: %d rows', len(frame))
    return frame


