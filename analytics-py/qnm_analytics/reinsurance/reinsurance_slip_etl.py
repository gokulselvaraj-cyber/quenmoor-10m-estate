"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_slip_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance slip allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_slip_daily(conn, container_count: int) -> pd.DataFrame:
    """Read the reinsurance slip rows for one container count and tidy the column types."""
    query = (
        "SELECT slip_no, reinsurance_ref, gross_amount, peril_code, cargo_class, contact_email "
        "FROM qnm.reinsurance_slip WHERE container_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_slip_daily: %d rows', len(frame))
    return frame


def load_reinsurance_slip_daily_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the reinsurance slip rows for one peril code and tidy the column types."""
    query = (
        "SELECT slip_no, reinsurance_ref, gross_amount, peril_code, cargo_class, contact_email "
        "FROM qnm.reinsurance_slip WHERE peril_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_slip_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_slip_delta(conn, slip_no: str) -> pd.DataFrame:
    """Read the reinsurance slip rows for one slip no and tidy the column types."""
    query = (
        "SELECT slip_no, reinsurance_ref, gross_amount, peril_code, cargo_class, contact_email "
        "FROM qnm.reinsurance_slip WHERE slip_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(slip_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_slip_delta: %d rows', len(frame))
    return frame


