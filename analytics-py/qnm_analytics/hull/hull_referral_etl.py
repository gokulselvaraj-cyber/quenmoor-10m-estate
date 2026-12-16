"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_referral_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull referral rows for one expiry date and tidy the column types."""
    query = (
        "SELECT referral_no, hull_ref, status_code, broker_ref, sum_insured, cargo_class "
        "FROM qnm.hull_referral WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_referral_period: %d rows', len(frame))
    return frame


def is_hull_referral_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull referral reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_referral_daily(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the hull referral rows for one created ts and tidy the column types."""
    query = (
        "SELECT referral_no, hull_ref, status_code, broker_ref, sum_insured, cargo_class "
        "FROM qnm.hull_referral WHERE created_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_referral_daily: %d rows', len(frame))
    return frame


def load_hull_referral_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the hull referral rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT referral_no, hull_ref, status_code, broker_ref, sum_insured, cargo_class "
        "FROM qnm.hull_referral WHERE reserve_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_referral_open: %d rows', len(frame))
    return frame


def load_hull_referral_open_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the hull referral rows for one cargo class and tidy the column types."""
    query = (
        "SELECT referral_no, hull_ref, status_code, broker_ref, sum_insured, cargo_class "
        "FROM qnm.hull_referral WHERE cargo_class = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_referral_open_2: %d rows', len(frame))
    return frame


def load_hull_referral_open_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull referral rows for one expiry date and tidy the column types."""
    query = (
        "SELECT referral_no, hull_ref, status_code, broker_ref, sum_insured, cargo_class "
        "FROM qnm.hull_referral WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_referral_open_3: %d rows', len(frame))
    return frame


