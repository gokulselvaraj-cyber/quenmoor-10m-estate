"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_route_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the transit route rows for one rate pct and tidy the column types."""
    query = (
        "SELECT route_no, transit_ref, rate_pct, broker_ref, priority, line_count "
        "FROM qnm.transit_route WHERE rate_pct = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_route_daily: %d rows', len(frame))
    return frame


def load_transit_route_daily_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the transit route rows for one tax amount and tidy the column types."""
    query = (
        "SELECT route_no, transit_ref, rate_pct, broker_ref, priority, line_count "
        "FROM qnm.transit_route WHERE tax_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_route_daily_2: %d rows', len(frame))
    return frame


def load_transit_route_delta(conn, priority: int) -> pd.DataFrame:
    """Read the transit route rows for one priority and tidy the column types."""
    query = (
        "SELECT route_no, transit_ref, rate_pct, broker_ref, priority, line_count "
        "FROM qnm.transit_route WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_route_delta: %d rows', len(frame))
    return frame


def load_transit_route_open(conn, priority: int) -> pd.DataFrame:
    """Read the transit route rows for one priority and tidy the column types."""
    query = (
        "SELECT route_no, transit_ref, rate_pct, broker_ref, priority, line_count "
        "FROM qnm.transit_route WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_route_open: %d rows', len(frame))
    return frame


