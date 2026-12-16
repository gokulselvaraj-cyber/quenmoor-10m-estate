"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_commission_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit commission recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_commission_open(conn, commission_no: str) -> pd.DataFrame:
    """Read the transit commission rows for one commission no and tidy the column types."""
    query = (
        "SELECT commission_no, transit_ref, gross_weight_kg, surveyor_ref, cancelled_flag, created_by "
        "FROM qnm.transit_commission WHERE commission_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(commission_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_transit_commission_open: %d rows', len(frame))
    return frame


def load_transit_commission_delta(conn, created_by: str) -> pd.DataFrame:
    """Read the transit commission rows for one created by and tidy the column types."""
    query = (
        "SELECT commission_no, transit_ref, gross_weight_kg, surveyor_ref, cancelled_flag, created_by "
        "FROM qnm.transit_commission WHERE created_by = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_transit_commission_delta: %d rows', len(frame))
    return frame


def load_transit_commission_open_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the transit commission rows for one rate pct and tidy the column types."""
    query = (
        "SELECT commission_no, transit_ref, gross_weight_kg, surveyor_ref, cancelled_flag, created_by "
        "FROM qnm.transit_commission WHERE rate_pct = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_transit_commission_open_2: %d rows', len(frame))
    return frame


