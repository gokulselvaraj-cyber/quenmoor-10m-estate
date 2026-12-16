"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_referral_daily(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine referral rows for one marine ref and tidy the column types."""
    query = (
        "SELECT referral_no, marine_ref, treaty_ref, rate_pct, lien_flag, sum_insured "
        "FROM qnm.marine_referral WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_referral_daily: %d rows', len(frame))
    return frame


def load_marine_referral_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the marine referral rows for one settlement date and tidy the column types."""
    query = (
        "SELECT referral_no, marine_ref, treaty_ref, rate_pct, lien_flag, sum_insured "
        "FROM qnm.marine_referral WHERE settlement_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_referral_open: %d rows', len(frame))
    return frame


def is_marine_referral_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine referral posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_referral_delta(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the marine referral rows for one sum insured and tidy the column types."""
    query = (
        "SELECT referral_no, marine_ref, treaty_ref, rate_pct, lien_flag, sum_insured "
        "FROM qnm.marine_referral WHERE sum_insured = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_referral_delta: %d rows', len(frame))
    return frame


def is_marine_referral_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine referral loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_referral_open_2(conn, status_code: str) -> pd.DataFrame:
    """Read the marine referral rows for one status code and tidy the column types."""
    query = (
        "SELECT referral_no, marine_ref, treaty_ref, rate_pct, lien_flag, sum_insured "
        "FROM qnm.marine_referral WHERE status_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_referral_open_2: %d rows', len(frame))
    return frame


def load_marine_referral_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine referral rows for one expiry date and tidy the column types."""
    query = (
        "SELECT referral_no, marine_ref, treaty_ref, rate_pct, lien_flag, sum_insured "
        "FROM qnm.marine_referral WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_referral_period: %d rows', len(frame))
    return frame


def is_marine_referral_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine referral archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_referral_delta_2(conn, status_code: str) -> pd.DataFrame:
    """Read the marine referral rows for one status code and tidy the column types."""
    query = (
        "SELECT referral_no, marine_ref, treaty_ref, rate_pct, lien_flag, sum_insured "
        "FROM qnm.marine_referral WHERE status_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_referral_delta_2: %d rows', len(frame))
    return frame


