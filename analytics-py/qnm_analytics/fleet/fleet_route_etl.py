"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_route_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the fleet route rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT route_no, fleet_ref, quantity, treaty_ref, broker_ref, deductible_amount "
        "FROM qnm.fleet_route WHERE treaty_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_route_period: %d rows', len(frame))
    return frame


def load_fleet_route_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the fleet route rows for one tax amount and tidy the column types."""
    query = (
        "SELECT route_no, fleet_ref, quantity, treaty_ref, broker_ref, deductible_amount "
        "FROM qnm.fleet_route WHERE tax_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_route_delta: %d rows', len(frame))
    return frame


def load_fleet_route_daily(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet route rows for one quantity and tidy the column types."""
    query = (
        "SELECT route_no, fleet_ref, quantity, treaty_ref, broker_ref, deductible_amount "
        "FROM qnm.fleet_route WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_route_daily: %d rows', len(frame))
    return frame


def load_fleet_route_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the fleet route rows for one broker ref and tidy the column types."""
    query = (
        "SELECT route_no, fleet_ref, quantity, treaty_ref, broker_ref, deductible_amount "
        "FROM qnm.fleet_route WHERE broker_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_route_open: %d rows', len(frame))
    return frame


def load_fleet_route_period_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the fleet route rows for one tax amount and tidy the column types."""
    query = (
        "SELECT route_no, fleet_ref, quantity, treaty_ref, broker_ref, deductible_amount "
        "FROM qnm.fleet_route WHERE tax_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_route_period_2: %d rows', len(frame))
    return frame


