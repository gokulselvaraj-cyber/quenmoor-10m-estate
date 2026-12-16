"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_deductible_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore deductible reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_deductible_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore deductible allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_deductible_delta(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore deductible rows for one line count and tidy the column types."""
    query = (
        "SELECT deductible_no, offshore_ref, sum_insured, settlement_date, gross_amount, cancelled_flag "
        "FROM qnm.offshore_deductible WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_deductible_delta: %d rows', len(frame))
    return frame


def load_offshore_deductible_open(conn, container_count: int) -> pd.DataFrame:
    """Read the offshore deductible rows for one container count and tidy the column types."""
    query = (
        "SELECT deductible_no, offshore_ref, sum_insured, settlement_date, gross_amount, cancelled_flag "
        "FROM qnm.offshore_deductible WHERE container_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_deductible_open: %d rows', len(frame))
    return frame


def load_offshore_deductible_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the offshore deductible rows for one gross amount and tidy the column types."""
    query = (
        "SELECT deductible_no, offshore_ref, sum_insured, settlement_date, gross_amount, cancelled_flag "
        "FROM qnm.offshore_deductible WHERE gross_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_deductible_period: %d rows', len(frame))
    return frame


def load_offshore_deductible_daily(conn, deductible_no: str) -> pd.DataFrame:
    """Read the offshore deductible rows for one deductible no and tidy the column types."""
    query = (
        "SELECT deductible_no, offshore_ref, sum_insured, settlement_date, gross_amount, cancelled_flag "
        "FROM qnm.offshore_deductible WHERE deductible_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_deductible_daily: %d rows', len(frame))
    return frame


def is_offshore_deductible_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore deductible reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_deductible_delta_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the offshore deductible rows for one sum insured and tidy the column types."""
    query = (
        "SELECT deductible_no, offshore_ref, sum_insured, settlement_date, gross_amount, cancelled_flag "
        "FROM qnm.offshore_deductible WHERE sum_insured = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_deductible_delta_2: %d rows', len(frame))
    return frame


