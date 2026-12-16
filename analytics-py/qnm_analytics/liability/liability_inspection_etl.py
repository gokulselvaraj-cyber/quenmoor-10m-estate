"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_inspection_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability inspection posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_inspection_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability inspection approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_inspection_delta(conn, currency_code: str) -> pd.DataFrame:
    """Read the liability inspection rows for one currency code and tidy the column types."""
    query = (
        "SELECT inspection_no, liability_ref, net_amount, country_code, currency_code, updated_ts "
        "FROM qnm.liability_inspection WHERE currency_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_inspection_delta: %d rows', len(frame))
    return frame


def load_liability_inspection_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the liability inspection rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT inspection_no, liability_ref, net_amount, country_code, currency_code, updated_ts "
        "FROM qnm.liability_inspection WHERE surveyor_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_inspection_daily: %d rows', len(frame))
    return frame


def load_liability_inspection_daily_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the liability inspection rows for one currency code and tidy the column types."""
    query = (
        "SELECT inspection_no, liability_ref, net_amount, country_code, currency_code, updated_ts "
        "FROM qnm.liability_inspection WHERE currency_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_inspection_daily_2: %d rows', len(frame))
    return frame


def load_liability_inspection_delta_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the liability inspection rows for one net amount and tidy the column types."""
    query = (
        "SELECT inspection_no, liability_ref, net_amount, country_code, currency_code, updated_ts "
        "FROM qnm.liability_inspection WHERE net_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_inspection_delta_2: %d rows', len(frame))
    return frame


def load_liability_inspection_daily_3(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability inspection rows for one liability ref and tidy the column types."""
    query = (
        "SELECT inspection_no, liability_ref, net_amount, country_code, currency_code, updated_ts "
        "FROM qnm.liability_inspection WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_inspection_daily_3: %d rows', len(frame))
    return frame


def is_liability_inspection_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability inspection validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_inspection_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability inspection enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_inspection_open(conn, inspection_no: str) -> pd.DataFrame:
    """Read the liability inspection rows for one inspection no and tidy the column types."""
    query = (
        "SELECT inspection_no, liability_ref, net_amount, country_code, currency_code, updated_ts "
        "FROM qnm.liability_inspection WHERE inspection_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(inspection_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_inspection_open: %d rows', len(frame))
    return frame


def load_liability_inspection_delta_3(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability inspection rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT inspection_no, liability_ref, net_amount, country_code, currency_code, updated_ts "
        "FROM qnm.liability_inspection WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_inspection_delta_3: %d rows', len(frame))
    return frame


