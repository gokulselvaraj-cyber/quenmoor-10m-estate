"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_document_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the offshore document rows for one created ts and tidy the column types."""
    query = (
        "SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag "
        "FROM qnm.offshore_document WHERE created_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_document_delta: %d rows', len(frame))
    return frame


def is_offshore_document_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore document reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_document_period(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore document rows for one peril code and tidy the column types."""
    query = (
        "SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag "
        "FROM qnm.offshore_document WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_document_period: %d rows', len(frame))
    return frame


def load_offshore_document_delta_2(conn, document_no: str) -> pd.DataFrame:
    """Read the offshore document rows for one document no and tidy the column types."""
    query = (
        "SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag "
        "FROM qnm.offshore_document WHERE document_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(document_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_document_delta_2: %d rows', len(frame))
    return frame


def load_offshore_document_delta_3(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the offshore document rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag "
        "FROM qnm.offshore_document WHERE reserve_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_document_delta_3: %d rows', len(frame))
    return frame


def load_offshore_document_delta_4(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the offshore document rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag "
        "FROM qnm.offshore_document WHERE reserve_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_document_delta_4: %d rows', len(frame))
    return frame


def load_offshore_document_delta_5(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the offshore document rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag "
        "FROM qnm.offshore_document WHERE cancelled_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_document_delta_5: %d rows', len(frame))
    return frame


def load_offshore_document_daily(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore document rows for one peril code and tidy the column types."""
    query = (
        "SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag "
        "FROM qnm.offshore_document WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_document_daily: %d rows', len(frame))
    return frame


