"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_instalment_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the liability instalment rows for one broker ref and tidy the column types."""
    query = (
        "SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading "
        "FROM qnm.liability_instalment WHERE broker_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_liability_instalment_open: %d rows', len(frame))
    return frame


def load_liability_instalment_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the liability instalment rows for one remarks and tidy the column types."""
    query = (
        "SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading "
        "FROM qnm.liability_instalment WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_liability_instalment_daily: %d rows', len(frame))
    return frame


def load_liability_instalment_open_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the liability instalment rows for one broker ref and tidy the column types."""
    query = (
        "SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading "
        "FROM qnm.liability_instalment WHERE broker_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_liability_instalment_open_2: %d rows', len(frame))
    return frame


def load_liability_instalment_open_3(conn, instalment_no: str) -> pd.DataFrame:
    """Read the liability instalment rows for one instalment no and tidy the column types."""
    query = (
        "SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading "
        "FROM qnm.liability_instalment WHERE instalment_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(instalment_no,))
    log.info('load_liability_instalment_open_3: %d rows', len(frame))
    return frame


def is_liability_instalment_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability instalment enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_instalment_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability instalment rows for one effective date and tidy the column types."""
    query = (
        "SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading "
        "FROM qnm.liability_instalment WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_liability_instalment_period: %d rows', len(frame))
    return frame


def is_liability_instalment_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability instalment reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_instalment_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability instalment validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_instalment_daily_2(conn, instalment_no: str) -> pd.DataFrame:
    """Read the liability instalment rows for one instalment no and tidy the column types."""
    query = (
        "SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading "
        "FROM qnm.liability_instalment WHERE instalment_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(instalment_no,))
    log.info('load_liability_instalment_daily_2: %d rows', len(frame))
    return frame


def is_liability_instalment_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability instalment reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_instalment_period_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the liability instalment rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading "
        "FROM qnm.liability_instalment WHERE port_of_discharge = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_liability_instalment_period_2: %d rows', len(frame))
    return frame


def load_liability_instalment_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the liability instalment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading "
        "FROM qnm.liability_instalment WHERE cargo_class = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_liability_instalment_delta: %d rows', len(frame))
    return frame


def is_liability_instalment_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability instalment loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_instalment_period_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the liability instalment rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading "
        "FROM qnm.liability_instalment WHERE voyage_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_liability_instalment_period_3: %d rows', len(frame))
    return frame


def load_liability_instalment_open_4(conn, container_count: int) -> pd.DataFrame:
    """Read the liability instalment rows for one container count and tidy the column types."""
    query = (
        "SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading "
        "FROM qnm.liability_instalment WHERE container_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_liability_instalment_open_4: %d rows', len(frame))
    return frame


def load_liability_instalment_delta_2(conn, container_count: int) -> pd.DataFrame:
    """Read the liability instalment rows for one container count and tidy the column types."""
    query = (
        "SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading "
        "FROM qnm.liability_instalment WHERE container_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_liability_instalment_delta_2: %d rows', len(frame))
    return frame


