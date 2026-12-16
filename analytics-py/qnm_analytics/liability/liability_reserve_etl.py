"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_reserve_open(conn, reserve_no: str) -> pd.DataFrame:
    """Read the liability reserve rows for one reserve no and tidy the column types."""
    query = (
        "SELECT reserve_no, liability_ref, net_amount, remarks, gross_amount, peril_code "
        "FROM qnm.liability_reserve WHERE reserve_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_reserve_open: %d rows', len(frame))
    return frame


def is_liability_reserve_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability reserve recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_reserve_open_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the liability reserve rows for one peril code and tidy the column types."""
    query = (
        "SELECT reserve_no, liability_ref, net_amount, remarks, gross_amount, peril_code "
        "FROM qnm.liability_reserve WHERE peril_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_reserve_open_2: %d rows', len(frame))
    return frame


def is_liability_reserve_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability reserve validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_reserve_daily(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability reserve rows for one approved flag and tidy the column types."""
    query = (
        "SELECT reserve_no, liability_ref, net_amount, remarks, gross_amount, peril_code "
        "FROM qnm.liability_reserve WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_reserve_daily: %d rows', len(frame))
    return frame


