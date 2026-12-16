"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_invoice_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the hull invoice rows for one net amount and tidy the column types."""
    query = (
        "SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date "
        "FROM qnm.hull_invoice WHERE net_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_invoice_daily: %d rows', len(frame))
    return frame


def load_hull_invoice_period(conn, invoice_no: str) -> pd.DataFrame:
    """Read the hull invoice rows for one invoice no and tidy the column types."""
    query = (
        "SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date "
        "FROM qnm.hull_invoice WHERE invoice_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(invoice_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_invoice_period: %d rows', len(frame))
    return frame


def load_hull_invoice_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull invoice rows for one expiry date and tidy the column types."""
    query = (
        "SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date "
        "FROM qnm.hull_invoice WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_invoice_delta: %d rows', len(frame))
    return frame


def load_hull_invoice_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the hull invoice rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date "
        "FROM qnm.hull_invoice WHERE gross_weight_kg = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_invoice_daily_2: %d rows', len(frame))
    return frame


def load_hull_invoice_daily_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull invoice rows for one expiry date and tidy the column types."""
    query = (
        "SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date "
        "FROM qnm.hull_invoice WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_invoice_daily_3: %d rows', len(frame))
    return frame


def load_hull_invoice_delta_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the hull invoice rows for one currency code and tidy the column types."""
    query = (
        "SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date "
        "FROM qnm.hull_invoice WHERE currency_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_invoice_delta_2: %d rows', len(frame))
    return frame


def load_hull_invoice_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the hull invoice rows for one updated ts and tidy the column types."""
    query = (
        "SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date "
        "FROM qnm.hull_invoice WHERE updated_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_invoice_open: %d rows', len(frame))
    return frame


def load_hull_invoice_period_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the hull invoice rows for one net amount and tidy the column types."""
    query = (
        "SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date "
        "FROM qnm.hull_invoice WHERE net_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_invoice_period_2: %d rows', len(frame))
    return frame


def is_hull_invoice_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull invoice re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_invoice_daily_4(conn, invoice_no: str) -> pd.DataFrame:
    """Read the hull invoice rows for one invoice no and tidy the column types."""
    query = (
        "SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date "
        "FROM qnm.hull_invoice WHERE invoice_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(invoice_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_invoice_daily_4: %d rows', len(frame))
    return frame


def load_hull_invoice_daily_5(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the hull invoice rows for one net amount and tidy the column types."""
    query = (
        "SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date "
        "FROM qnm.hull_invoice WHERE net_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_invoice_daily_5: %d rows', len(frame))
    return frame


