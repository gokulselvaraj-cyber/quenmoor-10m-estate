"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_inspection_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland inspection rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount "
        "FROM qnm.inland_inspection WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_inspection_open: %d rows', len(frame))
    return frame


def load_inland_inspection_open_2(conn, inspection_no: str) -> pd.DataFrame:
    """Read the inland inspection rows for one inspection no and tidy the column types."""
    query = (
        "SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount "
        "FROM qnm.inland_inspection WHERE inspection_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inspection_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_inspection_open_2: %d rows', len(frame))
    return frame


def load_inland_inspection_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the inland inspection rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount "
        "FROM qnm.inland_inspection WHERE surveyor_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_inspection_delta: %d rows', len(frame))
    return frame


def load_inland_inspection_delta_2(conn, line_count: int) -> pd.DataFrame:
    """Read the inland inspection rows for one line count and tidy the column types."""
    query = (
        "SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount "
        "FROM qnm.inland_inspection WHERE line_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_inspection_delta_2: %d rows', len(frame))
    return frame


def load_inland_inspection_open_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the inland inspection rows for one net amount and tidy the column types."""
    query = (
        "SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount "
        "FROM qnm.inland_inspection WHERE net_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_inspection_open_3: %d rows', len(frame))
    return frame


def load_inland_inspection_period(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the inland inspection rows for one created ts and tidy the column types."""
    query = (
        "SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount "
        "FROM qnm.inland_inspection WHERE created_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_inspection_period: %d rows', len(frame))
    return frame


def is_inland_inspection_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland inspection posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_inspection_daily(conn, line_count: int) -> pd.DataFrame:
    """Read the inland inspection rows for one line count and tidy the column types."""
    query = (
        "SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount "
        "FROM qnm.inland_inspection WHERE line_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_inspection_daily: %d rows', len(frame))
    return frame


def load_inland_inspection_delta_3(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland inspection rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount "
        "FROM qnm.inland_inspection WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_inspection_delta_3: %d rows', len(frame))
    return frame


def load_inland_inspection_daily_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the inland inspection rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount "
        "FROM qnm.inland_inspection WHERE surveyor_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_inspection_daily_2: %d rows', len(frame))
    return frame


def load_inland_inspection_daily_3(conn, line_count: int) -> pd.DataFrame:
    """Read the inland inspection rows for one line count and tidy the column types."""
    query = (
        "SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount "
        "FROM qnm.inland_inspection WHERE line_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_inspection_daily_3: %d rows', len(frame))
    return frame


def load_inland_inspection_open_4(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the inland inspection rows for one updated ts and tidy the column types."""
    query = (
        "SELECT inspection_no, inland_ref, country_code, reserve_amount, sum_insured, net_amount "
        "FROM qnm.inland_inspection WHERE updated_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_inspection_open_4: %d rows', len(frame))
    return frame


