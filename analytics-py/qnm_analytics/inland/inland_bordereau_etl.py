"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_bordereau_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland bordereau recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_bordereau_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the inland bordereau rows for one sum insured and tidy the column types."""
    query = (
        "SELECT bordereau_no, inland_ref, gross_amount, created_ts, sum_insured, voyage_ref "
        "FROM qnm.inland_bordereau WHERE sum_insured = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_bordereau_period: %d rows', len(frame))
    return frame


def load_inland_bordereau_period_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the inland bordereau rows for one updated ts and tidy the column types."""
    query = (
        "SELECT bordereau_no, inland_ref, gross_amount, created_ts, sum_insured, voyage_ref "
        "FROM qnm.inland_bordereau WHERE updated_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_bordereau_period_2: %d rows', len(frame))
    return frame


def is_inland_bordereau_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland bordereau reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_bordereau_daily(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the inland bordereau rows for one created ts and tidy the column types."""
    query = (
        "SELECT bordereau_no, inland_ref, gross_amount, created_ts, sum_insured, voyage_ref "
        "FROM qnm.inland_bordereau WHERE created_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_bordereau_daily: %d rows', len(frame))
    return frame


def load_inland_bordereau_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the inland bordereau rows for one created ts and tidy the column types."""
    query = (
        "SELECT bordereau_no, inland_ref, gross_amount, created_ts, sum_insured, voyage_ref "
        "FROM qnm.inland_bordereau WHERE created_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_bordereau_open: %d rows', len(frame))
    return frame


def is_inland_bordereau_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland bordereau reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_bordereau_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland bordereau enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_bordereau_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland bordereau reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


