"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_journal_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine journal reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_journal_period(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine journal rows for one marine ref and tidy the column types."""
    query = (
        "SELECT journal_no, marine_ref, country_code, created_ts, tax_amount, currency_code "
        "FROM qnm.marine_journal WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_journal_period: %d rows', len(frame))
    return frame


def load_marine_journal_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the marine journal rows for one country code and tidy the column types."""
    query = (
        "SELECT journal_no, marine_ref, country_code, created_ts, tax_amount, currency_code "
        "FROM qnm.marine_journal WHERE country_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_journal_delta: %d rows', len(frame))
    return frame


def load_marine_journal_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the marine journal rows for one country code and tidy the column types."""
    query = (
        "SELECT journal_no, marine_ref, country_code, created_ts, tax_amount, currency_code "
        "FROM qnm.marine_journal WHERE country_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_journal_daily: %d rows', len(frame))
    return frame


def load_marine_journal_daily_2(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine journal rows for one marine ref and tidy the column types."""
    query = (
        "SELECT journal_no, marine_ref, country_code, created_ts, tax_amount, currency_code "
        "FROM qnm.marine_journal WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_journal_daily_2: %d rows', len(frame))
    return frame


def load_marine_journal_daily_3(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine journal rows for one marine ref and tidy the column types."""
    query = (
        "SELECT journal_no, marine_ref, country_code, created_ts, tax_amount, currency_code "
        "FROM qnm.marine_journal WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_journal_daily_3: %d rows', len(frame))
    return frame


def load_marine_journal_delta_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the marine journal rows for one approved flag and tidy the column types."""
    query = (
        "SELECT journal_no, marine_ref, country_code, created_ts, tax_amount, currency_code "
        "FROM qnm.marine_journal WHERE approved_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_journal_delta_2: %d rows', len(frame))
    return frame


def is_marine_journal_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine journal extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_journal_delta_3(conn, journal_no: str) -> pd.DataFrame:
    """Read the marine journal rows for one journal no and tidy the column types."""
    query = (
        "SELECT journal_no, marine_ref, country_code, created_ts, tax_amount, currency_code "
        "FROM qnm.marine_journal WHERE journal_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(journal_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_journal_delta_3: %d rows', len(frame))
    return frame


def is_marine_journal_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine journal re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_journal_period_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine journal rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT journal_no, marine_ref, country_code, created_ts, tax_amount, currency_code "
        "FROM qnm.marine_journal WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_journal_period_2: %d rows', len(frame))
    return frame


def load_marine_journal_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine journal rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT journal_no, marine_ref, country_code, created_ts, tax_amount, currency_code "
        "FROM qnm.marine_journal WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_journal_open: %d rows', len(frame))
    return frame


