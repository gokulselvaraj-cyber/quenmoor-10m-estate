"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_bordereau_period(conn, created_by: str) -> pd.DataFrame:
    """Read the marine bordereau rows for one created by and tidy the column types."""
    query = (
        "SELECT bordereau_no, marine_ref, priority, port_of_discharge, voyage_ref, cargo_class "
        "FROM qnm.marine_bordereau WHERE created_by = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_marine_bordereau_period: %d rows', len(frame))
    return frame


def is_marine_bordereau_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine bordereau flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_bordereau_period_2(conn, priority: int) -> pd.DataFrame:
    """Read the marine bordereau rows for one priority and tidy the column types."""
    query = (
        "SELECT bordereau_no, marine_ref, priority, port_of_discharge, voyage_ref, cargo_class "
        "FROM qnm.marine_bordereau WHERE priority = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_marine_bordereau_period_2: %d rows', len(frame))
    return frame


def is_marine_bordereau_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine bordereau loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_bordereau_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the marine bordereau rows for one cargo class and tidy the column types."""
    query = (
        "SELECT bordereau_no, marine_ref, priority, port_of_discharge, voyage_ref, cargo_class "
        "FROM qnm.marine_bordereau WHERE cargo_class = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_marine_bordereau_open: %d rows', len(frame))
    return frame


