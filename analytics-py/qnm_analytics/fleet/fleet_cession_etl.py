"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_cession_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the fleet cession rows for one net amount and tidy the column types."""
    query = (
        "SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading "
        "FROM qnm.fleet_cession WHERE net_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_cession_daily: %d rows', len(frame))
    return frame


def is_fleet_cession_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet cession reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_cession_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet cession extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_cession_period(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the fleet cession rows for one lien flag and tidy the column types."""
    query = (
        "SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading "
        "FROM qnm.fleet_cession WHERE lien_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_cession_period: %d rows', len(frame))
    return frame


def load_fleet_cession_daily_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet cession rows for one sum insured and tidy the column types."""
    query = (
        "SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading "
        "FROM qnm.fleet_cession WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_cession_daily_2: %d rows', len(frame))
    return frame


def load_fleet_cession_period_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the fleet cession rows for one lien flag and tidy the column types."""
    query = (
        "SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading "
        "FROM qnm.fleet_cession WHERE lien_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_cession_period_2: %d rows', len(frame))
    return frame


def is_fleet_cession_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet cession reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_cession_period_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet cession rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading "
        "FROM qnm.fleet_cession WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_cession_period_3: %d rows', len(frame))
    return frame


def load_fleet_cession_open(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet cession rows for one approved flag and tidy the column types."""
    query = (
        "SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading "
        "FROM qnm.fleet_cession WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_cession_open: %d rows', len(frame))
    return frame


def load_fleet_cession_period_4(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet cession rows for one remarks and tidy the column types."""
    query = (
        "SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading "
        "FROM qnm.fleet_cession WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_cession_period_4: %d rows', len(frame))
    return frame


def load_fleet_cession_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet cession rows for one approved flag and tidy the column types."""
    query = (
        "SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading "
        "FROM qnm.fleet_cession WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_cession_delta: %d rows', len(frame))
    return frame


def load_fleet_cession_delta_2(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet cession rows for one quantity and tidy the column types."""
    query = (
        "SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading "
        "FROM qnm.fleet_cession WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_cession_delta_2: %d rows', len(frame))
    return frame


def load_fleet_cession_daily_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet cession rows for one approved flag and tidy the column types."""
    query = (
        "SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading "
        "FROM qnm.fleet_cession WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_cession_daily_3: %d rows', len(frame))
    return frame


def load_fleet_cession_open_2(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet cession rows for one quantity and tidy the column types."""
    query = (
        "SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading "
        "FROM qnm.fleet_cession WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_cession_open_2: %d rows', len(frame))
    return frame


