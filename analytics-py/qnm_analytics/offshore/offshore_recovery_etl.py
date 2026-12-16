"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_recovery_delta(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore recovery rows for one settlement date and tidy the column types."""
    query = (
        "SELECT recovery_no, offshore_ref, settlement_date, container_count, approved_flag, peril_code "
        "FROM qnm.offshore_recovery WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_recovery_delta: %d rows', len(frame))
    return frame


def load_offshore_recovery_period(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the offshore recovery rows for one approved flag and tidy the column types."""
    query = (
        "SELECT recovery_no, offshore_ref, settlement_date, container_count, approved_flag, peril_code "
        "FROM qnm.offshore_recovery WHERE approved_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_recovery_period: %d rows', len(frame))
    return frame


def load_offshore_recovery_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the offshore recovery rows for one created ts and tidy the column types."""
    query = (
        "SELECT recovery_no, offshore_ref, settlement_date, container_count, approved_flag, peril_code "
        "FROM qnm.offshore_recovery WHERE created_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_recovery_open: %d rows', len(frame))
    return frame


def is_offshore_recovery_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore recovery reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_recovery_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore recovery archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_recovery_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore recovery extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_recovery_period_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore recovery rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT recovery_no, offshore_ref, settlement_date, container_count, approved_flag, peril_code "
        "FROM qnm.offshore_recovery WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_recovery_period_2: %d rows', len(frame))
    return frame


def is_offshore_recovery_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore recovery recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_recovery_open_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore recovery rows for one peril code and tidy the column types."""
    query = (
        "SELECT recovery_no, offshore_ref, settlement_date, container_count, approved_flag, peril_code "
        "FROM qnm.offshore_recovery WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_recovery_open_2: %d rows', len(frame))
    return frame


def is_offshore_recovery_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore recovery enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_recovery_delta_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore recovery rows for one settlement date and tidy the column types."""
    query = (
        "SELECT recovery_no, offshore_ref, settlement_date, container_count, approved_flag, peril_code "
        "FROM qnm.offshore_recovery WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_recovery_delta_2: %d rows', len(frame))
    return frame


def load_offshore_recovery_open_3(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the offshore recovery rows for one rate pct and tidy the column types."""
    query = (
        "SELECT recovery_no, offshore_ref, settlement_date, container_count, approved_flag, peril_code "
        "FROM qnm.offshore_recovery WHERE rate_pct = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_recovery_open_3: %d rows', len(frame))
    return frame


def is_offshore_recovery_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore recovery validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_recovery_period_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the offshore recovery rows for one effective date and tidy the column types."""
    query = (
        "SELECT recovery_no, offshore_ref, settlement_date, container_count, approved_flag, peril_code "
        "FROM qnm.offshore_recovery WHERE effective_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_recovery_period_3: %d rows', len(frame))
    return frame


def load_offshore_recovery_open_4(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the offshore recovery rows for one approved flag and tidy the column types."""
    query = (
        "SELECT recovery_no, offshore_ref, settlement_date, container_count, approved_flag, peril_code "
        "FROM qnm.offshore_recovery WHERE approved_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_recovery_open_4: %d rows', len(frame))
    return frame


