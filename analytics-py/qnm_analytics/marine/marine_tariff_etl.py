"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_tariff_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the marine tariff rows for one created by and tidy the column types."""
    query = (
        "SELECT tariff_no, marine_ref, gross_amount, deductible_amount, net_amount, rate_pct "
        "FROM qnm.marine_tariff WHERE created_by = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_tariff_daily: %d rows', len(frame))
    return frame


def load_marine_tariff_period(conn, quantity: int) -> pd.DataFrame:
    """Read the marine tariff rows for one quantity and tidy the column types."""
    query = (
        "SELECT tariff_no, marine_ref, gross_amount, deductible_amount, net_amount, rate_pct "
        "FROM qnm.marine_tariff WHERE quantity = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_tariff_period: %d rows', len(frame))
    return frame


def load_marine_tariff_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the marine tariff rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT tariff_no, marine_ref, gross_amount, deductible_amount, net_amount, rate_pct "
        "FROM qnm.marine_tariff WHERE deductible_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_tariff_open: %d rows', len(frame))
    return frame


def is_marine_tariff_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine tariff recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_tariff_open_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the marine tariff rows for one rate pct and tidy the column types."""
    query = (
        "SELECT tariff_no, marine_ref, gross_amount, deductible_amount, net_amount, rate_pct "
        "FROM qnm.marine_tariff WHERE rate_pct = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_tariff_open_2: %d rows', len(frame))
    return frame


def load_marine_tariff_open_3(conn, created_by: str) -> pd.DataFrame:
    """Read the marine tariff rows for one created by and tidy the column types."""
    query = (
        "SELECT tariff_no, marine_ref, gross_amount, deductible_amount, net_amount, rate_pct "
        "FROM qnm.marine_tariff WHERE created_by = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_tariff_open_3: %d rows', len(frame))
    return frame


def load_marine_tariff_period_2(conn, tariff_no: str) -> pd.DataFrame:
    """Read the marine tariff rows for one tariff no and tidy the column types."""
    query = (
        "SELECT tariff_no, marine_ref, gross_amount, deductible_amount, net_amount, rate_pct "
        "FROM qnm.marine_tariff WHERE tariff_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(tariff_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_tariff_period_2: %d rows', len(frame))
    return frame


def load_marine_tariff_daily_2(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine tariff rows for one marine ref and tidy the column types."""
    query = (
        "SELECT tariff_no, marine_ref, gross_amount, deductible_amount, net_amount, rate_pct "
        "FROM qnm.marine_tariff WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_tariff_daily_2: %d rows', len(frame))
    return frame


