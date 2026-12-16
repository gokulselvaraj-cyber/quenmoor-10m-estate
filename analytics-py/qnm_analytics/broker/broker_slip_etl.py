"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_slip_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker slip reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_slip_daily(conn, peril_code: str) -> pd.DataFrame:
    """Read the broker slip rows for one peril code and tidy the column types."""
    query = (
        "SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code "
        "FROM qnm.broker_slip WHERE peril_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_slip_daily: %d rows', len(frame))
    return frame


def load_broker_slip_delta(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the broker slip rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code "
        "FROM qnm.broker_slip WHERE port_of_discharge = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_slip_delta: %d rows', len(frame))
    return frame


def load_broker_slip_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker slip rows for one broker ref and tidy the column types."""
    query = (
        "SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code "
        "FROM qnm.broker_slip WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_slip_open: %d rows', len(frame))
    return frame


def load_broker_slip_period(conn, status_code: str) -> pd.DataFrame:
    """Read the broker slip rows for one status code and tidy the column types."""
    query = (
        "SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code "
        "FROM qnm.broker_slip WHERE status_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_slip_period: %d rows', len(frame))
    return frame


def load_broker_slip_daily_2(conn, status_code: str) -> pd.DataFrame:
    """Read the broker slip rows for one status code and tidy the column types."""
    query = (
        "SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code "
        "FROM qnm.broker_slip WHERE status_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_slip_daily_2: %d rows', len(frame))
    return frame


def is_broker_slip_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker slip screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_slip_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker slip posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_slip_daily_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the broker slip rows for one net amount and tidy the column types."""
    query = (
        "SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code "
        "FROM qnm.broker_slip WHERE net_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_slip_daily_3: %d rows', len(frame))
    return frame


def load_broker_slip_period_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the broker slip rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT slip_no, broker_ref, port_of_loading, deductible_amount, reserve_amount, peril_code "
        "FROM qnm.broker_slip WHERE reserve_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_slip_period_2: %d rows', len(frame))
    return frame


