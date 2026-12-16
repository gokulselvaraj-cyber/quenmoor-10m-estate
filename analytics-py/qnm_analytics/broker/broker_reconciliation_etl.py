"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_reconciliation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker reconciliation reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_reconciliation_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the broker reconciliation rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT reconciliation_no, broker_ref, lien_flag, cancelled_flag, surveyor_ref, port_of_discharge "
        "FROM qnm.broker_reconciliation WHERE cancelled_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_broker_reconciliation_daily: %d rows', len(frame))
    return frame


def is_broker_reconciliation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker reconciliation reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_reconciliation_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the broker reconciliation rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, broker_ref, lien_flag, cancelled_flag, surveyor_ref, port_of_discharge "
        "FROM qnm.broker_reconciliation WHERE surveyor_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_broker_reconciliation_delta: %d rows', len(frame))
    return frame


def is_broker_reconciliation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker reconciliation validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_reconciliation_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker reconciliation reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_reconciliation_daily_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the broker reconciliation rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, broker_ref, lien_flag, cancelled_flag, surveyor_ref, port_of_discharge "
        "FROM qnm.broker_reconciliation WHERE voyage_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_broker_reconciliation_daily_2: %d rows', len(frame))
    return frame


def is_broker_reconciliation_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker reconciliation validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


