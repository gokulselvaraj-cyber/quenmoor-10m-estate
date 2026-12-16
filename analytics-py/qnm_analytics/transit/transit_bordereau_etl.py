"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_bordereau_open(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit bordereau rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT bordereau_no, transit_ref, treaty_ref, remarks, reserve_amount, insured_name "
        "FROM qnm.transit_bordereau WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_bordereau_open: %d rows', len(frame))
    return frame


def is_transit_bordereau_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit bordereau reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_bordereau_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the transit bordereau rows for one insured name and tidy the column types."""
    query = (
        "SELECT bordereau_no, transit_ref, treaty_ref, remarks, reserve_amount, insured_name "
        "FROM qnm.transit_bordereau WHERE insured_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_bordereau_open_2: %d rows', len(frame))
    return frame


def load_transit_bordereau_open_3(conn, bordereau_no: str) -> pd.DataFrame:
    """Read the transit bordereau rows for one bordereau no and tidy the column types."""
    query = (
        "SELECT bordereau_no, transit_ref, treaty_ref, remarks, reserve_amount, insured_name "
        "FROM qnm.transit_bordereau WHERE bordereau_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(bordereau_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_bordereau_open_3: %d rows', len(frame))
    return frame


def load_transit_bordereau_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the transit bordereau rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT bordereau_no, transit_ref, treaty_ref, remarks, reserve_amount, insured_name "
        "FROM qnm.transit_bordereau WHERE cancelled_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_bordereau_period: %d rows', len(frame))
    return frame


def load_transit_bordereau_delta(conn, bordereau_no: str) -> pd.DataFrame:
    """Read the transit bordereau rows for one bordereau no and tidy the column types."""
    query = (
        "SELECT bordereau_no, transit_ref, treaty_ref, remarks, reserve_amount, insured_name "
        "FROM qnm.transit_bordereau WHERE bordereau_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(bordereau_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_bordereau_delta: %d rows', len(frame))
    return frame


