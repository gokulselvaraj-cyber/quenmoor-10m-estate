"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_slip_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit slip approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_slip_daily(conn, slip_no: str) -> pd.DataFrame:
    """Read the transit slip rows for one slip no and tidy the column types."""
    query = (
        "SELECT slip_no, transit_ref, effective_date, settlement_date, expiry_date, sum_insured "
        "FROM qnm.transit_slip WHERE slip_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(slip_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_slip_daily: %d rows', len(frame))
    return frame


def load_transit_slip_delta(conn, slip_no: str) -> pd.DataFrame:
    """Read the transit slip rows for one slip no and tidy the column types."""
    query = (
        "SELECT slip_no, transit_ref, effective_date, settlement_date, expiry_date, sum_insured "
        "FROM qnm.transit_slip WHERE slip_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(slip_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_slip_delta: %d rows', len(frame))
    return frame


