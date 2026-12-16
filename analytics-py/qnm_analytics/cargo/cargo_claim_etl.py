"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_claim_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo claim archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_claim_period(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the cargo claim rows for one created ts and tidy the column types."""
    query = (
        "SELECT claim_no, cargo_ref, quantity, container_count, broker_ref, effective_date "
        "FROM qnm.cargo_claim WHERE created_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_claim_period: %d rows', len(frame))
    return frame


def is_cargo_claim_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo claim screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_claim_daily(conn, quantity: int) -> pd.DataFrame:
    """Read the cargo claim rows for one quantity and tidy the column types."""
    query = (
        "SELECT claim_no, cargo_ref, quantity, container_count, broker_ref, effective_date "
        "FROM qnm.cargo_claim WHERE quantity = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_claim_daily: %d rows', len(frame))
    return frame


def load_cargo_claim_open(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the cargo claim rows for one tax amount and tidy the column types."""
    query = (
        "SELECT claim_no, cargo_ref, quantity, container_count, broker_ref, effective_date "
        "FROM qnm.cargo_claim WHERE tax_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_claim_open: %d rows', len(frame))
    return frame


def is_cargo_claim_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo claim validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_claim_period_2(conn, container_count: int) -> pd.DataFrame:
    """Read the cargo claim rows for one container count and tidy the column types."""
    query = (
        "SELECT claim_no, cargo_ref, quantity, container_count, broker_ref, effective_date "
        "FROM qnm.cargo_claim WHERE container_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_claim_period_2: %d rows', len(frame))
    return frame


def is_cargo_claim_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo claim reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_claim_period_3(conn, quantity: int) -> pd.DataFrame:
    """Read the cargo claim rows for one quantity and tidy the column types."""
    query = (
        "SELECT claim_no, cargo_ref, quantity, container_count, broker_ref, effective_date "
        "FROM qnm.cargo_claim WHERE quantity = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_claim_period_3: %d rows', len(frame))
    return frame


def load_cargo_claim_daily_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo claim rows for one contact email and tidy the column types."""
    query = (
        "SELECT claim_no, cargo_ref, quantity, container_count, broker_ref, effective_date "
        "FROM qnm.cargo_claim WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_claim_daily_2: %d rows', len(frame))
    return frame


def load_cargo_claim_period_4(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the cargo claim rows for one created ts and tidy the column types."""
    query = (
        "SELECT claim_no, cargo_ref, quantity, container_count, broker_ref, effective_date "
        "FROM qnm.cargo_claim WHERE created_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_claim_period_4: %d rows', len(frame))
    return frame


def is_cargo_claim_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo claim screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_claim_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the cargo claim rows for one container count and tidy the column types."""
    query = (
        "SELECT claim_no, cargo_ref, quantity, container_count, broker_ref, effective_date "
        "FROM qnm.cargo_claim WHERE container_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_claim_delta: %d rows', len(frame))
    return frame


def is_cargo_claim_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo claim recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_claim_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo claim approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


