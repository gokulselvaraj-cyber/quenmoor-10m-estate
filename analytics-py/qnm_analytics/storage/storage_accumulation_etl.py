"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_accumulation_open(conn, peril_code: str) -> pd.DataFrame:
    """Read the storage accumulation rows for one peril code and tidy the column types."""
    query = (
        "SELECT accumulation_no, storage_ref, insured_name, rate_pct, gross_weight_kg, gross_amount "
        "FROM qnm.storage_accumulation WHERE peril_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_accumulation_open: %d rows', len(frame))
    return frame


def load_storage_accumulation_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage accumulation rows for one insured name and tidy the column types."""
    query = (
        "SELECT accumulation_no, storage_ref, insured_name, rate_pct, gross_weight_kg, gross_amount "
        "FROM qnm.storage_accumulation WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_accumulation_daily: %d rows', len(frame))
    return frame


def load_storage_accumulation_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the storage accumulation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT accumulation_no, storage_ref, insured_name, rate_pct, gross_weight_kg, gross_amount "
        "FROM qnm.storage_accumulation WHERE gross_weight_kg = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_accumulation_daily_2: %d rows', len(frame))
    return frame


def is_storage_accumulation_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage accumulation validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_accumulation_open_2(conn, country_code: str) -> pd.DataFrame:
    """Read the storage accumulation rows for one country code and tidy the column types."""
    query = (
        "SELECT accumulation_no, storage_ref, insured_name, rate_pct, gross_weight_kg, gross_amount "
        "FROM qnm.storage_accumulation WHERE country_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_accumulation_open_2: %d rows', len(frame))
    return frame


def is_storage_accumulation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage accumulation reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_accumulation_open_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the storage accumulation rows for one gross amount and tidy the column types."""
    query = (
        "SELECT accumulation_no, storage_ref, insured_name, rate_pct, gross_weight_kg, gross_amount "
        "FROM qnm.storage_accumulation WHERE gross_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_accumulation_open_3: %d rows', len(frame))
    return frame


def load_storage_accumulation_open_4(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the storage accumulation rows for one gross amount and tidy the column types."""
    query = (
        "SELECT accumulation_no, storage_ref, insured_name, rate_pct, gross_weight_kg, gross_amount "
        "FROM qnm.storage_accumulation WHERE gross_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_accumulation_open_4: %d rows', len(frame))
    return frame


def load_storage_accumulation_daily_3(conn, accumulation_no: str) -> pd.DataFrame:
    """Read the storage accumulation rows for one accumulation no and tidy the column types."""
    query = (
        "SELECT accumulation_no, storage_ref, insured_name, rate_pct, gross_weight_kg, gross_amount "
        "FROM qnm.storage_accumulation WHERE accumulation_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(accumulation_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_accumulation_daily_3: %d rows', len(frame))
    return frame


