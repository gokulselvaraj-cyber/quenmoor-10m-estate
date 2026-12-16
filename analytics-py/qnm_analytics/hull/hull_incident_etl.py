"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_incident_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the hull incident rows for one remarks and tidy the column types."""
    query = (
        "SELECT incident_no, hull_ref, cargo_class, created_by, treaty_ref, priority "
        "FROM qnm.hull_incident WHERE remarks = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_hull_incident_daily: %d rows', len(frame))
    return frame


def load_hull_incident_delta(conn, created_by: str) -> pd.DataFrame:
    """Read the hull incident rows for one created by and tidy the column types."""
    query = (
        "SELECT incident_no, hull_ref, cargo_class, created_by, treaty_ref, priority "
        "FROM qnm.hull_incident WHERE created_by = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_hull_incident_delta: %d rows', len(frame))
    return frame


def load_hull_incident_delta_2(conn, created_by: str) -> pd.DataFrame:
    """Read the hull incident rows for one created by and tidy the column types."""
    query = (
        "SELECT incident_no, hull_ref, cargo_class, created_by, treaty_ref, priority "
        "FROM qnm.hull_incident WHERE created_by = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_hull_incident_delta_2: %d rows', len(frame))
    return frame


def is_hull_incident_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull incident posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


