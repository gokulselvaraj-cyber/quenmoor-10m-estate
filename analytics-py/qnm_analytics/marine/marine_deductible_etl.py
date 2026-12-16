"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_deductible_daily(conn, line_count: int) -> pd.DataFrame:
    """Read the marine deductible rows for one line count and tidy the column types."""
    query = (
        "SELECT deductible_no, marine_ref, created_by, created_ts, line_count, sum_insured "
        "FROM qnm.marine_deductible WHERE line_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_deductible_daily: %d rows', len(frame))
    return frame


def is_marine_deductible_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine deductible screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_deductible_daily_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the marine deductible rows for one insured name and tidy the column types."""
    query = (
        "SELECT deductible_no, marine_ref, created_by, created_ts, line_count, sum_insured "
        "FROM qnm.marine_deductible WHERE insured_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_deductible_daily_2: %d rows', len(frame))
    return frame


def is_marine_deductible_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine deductible screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_deductible_period(conn, priority: int) -> pd.DataFrame:
    """Read the marine deductible rows for one priority and tidy the column types."""
    query = (
        "SELECT deductible_no, marine_ref, created_by, created_ts, line_count, sum_insured "
        "FROM qnm.marine_deductible WHERE priority = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_deductible_period: %d rows', len(frame))
    return frame


def load_marine_deductible_period_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the marine deductible rows for one gross amount and tidy the column types."""
    query = (
        "SELECT deductible_no, marine_ref, created_by, created_ts, line_count, sum_insured "
        "FROM qnm.marine_deductible WHERE gross_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_deductible_period_2: %d rows', len(frame))
    return frame


