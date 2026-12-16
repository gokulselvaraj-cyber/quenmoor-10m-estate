"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_settlement_delta(conn, settlement_no: str) -> pd.DataFrame:
    """Read the broker settlement rows for one settlement no and tidy the column types."""
    query = (
        "SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag "
        "FROM qnm.broker_settlement WHERE settlement_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_settlement_delta: %d rows', len(frame))
    return frame


def load_broker_settlement_delta_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the broker settlement rows for one port of loading and tidy the column types."""
    query = (
        "SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag "
        "FROM qnm.broker_settlement WHERE port_of_loading = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_settlement_delta_2: %d rows', len(frame))
    return frame


def is_broker_settlement_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker settlement flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_settlement_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the broker settlement rows for one effective date and tidy the column types."""
    query = (
        "SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag "
        "FROM qnm.broker_settlement WHERE effective_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_settlement_period: %d rows', len(frame))
    return frame


def load_broker_settlement_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the broker settlement rows for one effective date and tidy the column types."""
    query = (
        "SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag "
        "FROM qnm.broker_settlement WHERE effective_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_settlement_open: %d rows', len(frame))
    return frame


def load_broker_settlement_open_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the broker settlement rows for one port of loading and tidy the column types."""
    query = (
        "SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag "
        "FROM qnm.broker_settlement WHERE port_of_loading = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_settlement_open_2: %d rows', len(frame))
    return frame


def load_broker_settlement_delta_3(conn, quantity: int) -> pd.DataFrame:
    """Read the broker settlement rows for one quantity and tidy the column types."""
    query = (
        "SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag "
        "FROM qnm.broker_settlement WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_settlement_delta_3: %d rows', len(frame))
    return frame


def is_broker_settlement_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker settlement reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_settlement_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker settlement enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_settlement_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker settlement screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_settlement_delta_4(conn, quantity: int) -> pd.DataFrame:
    """Read the broker settlement rows for one quantity and tidy the column types."""
    query = (
        "SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag "
        "FROM qnm.broker_settlement WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_settlement_delta_4: %d rows', len(frame))
    return frame


def load_broker_settlement_open_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the broker settlement rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag "
        "FROM qnm.broker_settlement WHERE voyage_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_settlement_open_3: %d rows', len(frame))
    return frame


def load_broker_settlement_open_4(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the broker settlement rows for one port of loading and tidy the column types."""
    query = (
        "SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag "
        "FROM qnm.broker_settlement WHERE port_of_loading = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_settlement_open_4: %d rows', len(frame))
    return frame


