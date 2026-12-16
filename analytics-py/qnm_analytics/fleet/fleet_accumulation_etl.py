"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_accumulation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet accumulation loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_accumulation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet accumulation screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_accumulation_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the fleet accumulation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT accumulation_no, fleet_ref, line_count, voyage_ref, created_ts, quantity "
        "FROM qnm.fleet_accumulation WHERE gross_weight_kg = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_accumulation_period: %d rows', len(frame))
    return frame


def load_fleet_accumulation_period_2(conn, accumulation_no: str) -> pd.DataFrame:
    """Read the fleet accumulation rows for one accumulation no and tidy the column types."""
    query = (
        "SELECT accumulation_no, fleet_ref, line_count, voyage_ref, created_ts, quantity "
        "FROM qnm.fleet_accumulation WHERE accumulation_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(accumulation_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_accumulation_period_2: %d rows', len(frame))
    return frame


def load_fleet_accumulation_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the fleet accumulation rows for one updated ts and tidy the column types."""
    query = (
        "SELECT accumulation_no, fleet_ref, line_count, voyage_ref, created_ts, quantity "
        "FROM qnm.fleet_accumulation WHERE updated_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_accumulation_daily: %d rows', len(frame))
    return frame


