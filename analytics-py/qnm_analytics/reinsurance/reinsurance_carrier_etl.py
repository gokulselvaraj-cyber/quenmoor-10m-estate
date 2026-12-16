"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_carrier_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the reinsurance carrier rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT carrier_no, reinsurance_ref, treaty_ref, remarks, cargo_class, container_count "
        "FROM qnm.reinsurance_carrier WHERE treaty_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_reinsurance_carrier_open: %d rows', len(frame))
    return frame


def load_reinsurance_carrier_open_2(conn, remarks: str) -> pd.DataFrame:
    """Read the reinsurance carrier rows for one remarks and tidy the column types."""
    query = (
        "SELECT carrier_no, reinsurance_ref, treaty_ref, remarks, cargo_class, container_count "
        "FROM qnm.reinsurance_carrier WHERE remarks = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_reinsurance_carrier_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_carrier_period(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance carrier rows for one created by and tidy the column types."""
    query = (
        "SELECT carrier_no, reinsurance_ref, treaty_ref, remarks, cargo_class, container_count "
        "FROM qnm.reinsurance_carrier WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_reinsurance_carrier_period: %d rows', len(frame))
    return frame


def is_reinsurance_carrier_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance carrier reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_carrier_delta(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the reinsurance carrier rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT carrier_no, reinsurance_ref, treaty_ref, remarks, cargo_class, container_count "
        "FROM qnm.reinsurance_carrier WHERE gross_weight_kg = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    log.info('load_reinsurance_carrier_delta: %d rows', len(frame))
    return frame


def load_reinsurance_carrier_daily(conn, container_count: int) -> pd.DataFrame:
    """Read the reinsurance carrier rows for one container count and tidy the column types."""
    query = (
        "SELECT carrier_no, reinsurance_ref, treaty_ref, remarks, cargo_class, container_count "
        "FROM qnm.reinsurance_carrier WHERE container_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_reinsurance_carrier_daily: %d rows', len(frame))
    return frame


def load_reinsurance_carrier_daily_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance carrier rows for one created ts and tidy the column types."""
    query = (
        "SELECT carrier_no, reinsurance_ref, treaty_ref, remarks, cargo_class, container_count "
        "FROM qnm.reinsurance_carrier WHERE created_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_reinsurance_carrier_daily_2: %d rows', len(frame))
    return frame


