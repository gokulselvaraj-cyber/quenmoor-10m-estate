"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_accumulation_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the marine accumulation rows for one updated ts and tidy the column types."""
    query = (
        "SELECT accumulation_no, marine_ref, settlement_date, updated_ts, country_code, deductible_amount "
        "FROM qnm.marine_accumulation WHERE updated_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_accumulation_open: %d rows', len(frame))
    return frame


def is_marine_accumulation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine accumulation loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_accumulation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine accumulation screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_accumulation_open_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the marine accumulation rows for one tax amount and tidy the column types."""
    query = (
        "SELECT accumulation_no, marine_ref, settlement_date, updated_ts, country_code, deductible_amount "
        "FROM qnm.marine_accumulation WHERE tax_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_accumulation_open_2: %d rows', len(frame))
    return frame


def load_marine_accumulation_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the marine accumulation rows for one insured name and tidy the column types."""
    query = (
        "SELECT accumulation_no, marine_ref, settlement_date, updated_ts, country_code, deductible_amount "
        "FROM qnm.marine_accumulation WHERE insured_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_accumulation_period: %d rows', len(frame))
    return frame


def load_marine_accumulation_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the marine accumulation rows for one updated ts and tidy the column types."""
    query = (
        "SELECT accumulation_no, marine_ref, settlement_date, updated_ts, country_code, deductible_amount "
        "FROM qnm.marine_accumulation WHERE updated_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_accumulation_daily: %d rows', len(frame))
    return frame


def load_marine_accumulation_open_3(conn, accumulation_no: str) -> pd.DataFrame:
    """Read the marine accumulation rows for one accumulation no and tidy the column types."""
    query = (
        "SELECT accumulation_no, marine_ref, settlement_date, updated_ts, country_code, deductible_amount "
        "FROM qnm.marine_accumulation WHERE accumulation_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(accumulation_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_accumulation_open_3: %d rows', len(frame))
    return frame


def is_marine_accumulation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine accumulation enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_accumulation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine accumulation validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_accumulation_delta(conn, peril_code: str) -> pd.DataFrame:
    """Read the marine accumulation rows for one peril code and tidy the column types."""
    query = (
        "SELECT accumulation_no, marine_ref, settlement_date, updated_ts, country_code, deductible_amount "
        "FROM qnm.marine_accumulation WHERE peril_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_accumulation_delta: %d rows', len(frame))
    return frame


def load_marine_accumulation_daily_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the marine accumulation rows for one settlement date and tidy the column types."""
    query = (
        "SELECT accumulation_no, marine_ref, settlement_date, updated_ts, country_code, deductible_amount "
        "FROM qnm.marine_accumulation WHERE settlement_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_accumulation_daily_2: %d rows', len(frame))
    return frame


def load_marine_accumulation_period_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the marine accumulation rows for one updated ts and tidy the column types."""
    query = (
        "SELECT accumulation_no, marine_ref, settlement_date, updated_ts, country_code, deductible_amount "
        "FROM qnm.marine_accumulation WHERE updated_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_accumulation_period_2: %d rows', len(frame))
    return frame


