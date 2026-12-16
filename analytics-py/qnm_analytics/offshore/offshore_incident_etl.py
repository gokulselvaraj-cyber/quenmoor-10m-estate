"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_incident_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore incident posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_incident_open(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore incident rows for one line count and tidy the column types."""
    query = (
        "SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount "
        "FROM qnm.offshore_incident WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_incident_open: %d rows', len(frame))
    return frame


def load_offshore_incident_open_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the offshore incident rows for one port of loading and tidy the column types."""
    query = (
        "SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount "
        "FROM qnm.offshore_incident WHERE port_of_loading = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_incident_open_2: %d rows', len(frame))
    return frame


def is_offshore_incident_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore incident reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_incident_open_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the offshore incident rows for one lien flag and tidy the column types."""
    query = (
        "SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount "
        "FROM qnm.offshore_incident WHERE lien_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_incident_open_3: %d rows', len(frame))
    return frame


def load_offshore_incident_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the offshore incident rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount "
        "FROM qnm.offshore_incident WHERE treaty_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_incident_period: %d rows', len(frame))
    return frame


def is_offshore_incident_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore incident archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_incident_period_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the offshore incident rows for one lien flag and tidy the column types."""
    query = (
        "SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount "
        "FROM qnm.offshore_incident WHERE lien_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_incident_period_2: %d rows', len(frame))
    return frame


def load_offshore_incident_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the offshore incident rows for one effective date and tidy the column types."""
    query = (
        "SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount "
        "FROM qnm.offshore_incident WHERE effective_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_incident_daily: %d rows', len(frame))
    return frame


