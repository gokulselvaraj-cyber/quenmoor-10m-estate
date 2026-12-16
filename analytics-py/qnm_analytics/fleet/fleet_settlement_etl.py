"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_settlement_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the fleet settlement rows for one effective date and tidy the column types."""
    query = (
        "SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date "
        "FROM qnm.fleet_settlement WHERE effective_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_settlement_daily: %d rows', len(frame))
    return frame


def is_fleet_settlement_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet settlement recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_settlement_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the fleet settlement rows for one rate pct and tidy the column types."""
    query = (
        "SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date "
        "FROM qnm.fleet_settlement WHERE rate_pct = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_settlement_period: %d rows', len(frame))
    return frame


def load_fleet_settlement_daily_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet settlement rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date "
        "FROM qnm.fleet_settlement WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_settlement_daily_2: %d rows', len(frame))
    return frame


def load_fleet_settlement_daily_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the fleet settlement rows for one lien flag and tidy the column types."""
    query = (
        "SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date "
        "FROM qnm.fleet_settlement WHERE lien_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_settlement_daily_3: %d rows', len(frame))
    return frame


def load_fleet_settlement_period_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the fleet settlement rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date "
        "FROM qnm.fleet_settlement WHERE reserve_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_settlement_period_2: %d rows', len(frame))
    return frame


def load_fleet_settlement_period_3(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the fleet settlement rows for one rate pct and tidy the column types."""
    query = (
        "SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date "
        "FROM qnm.fleet_settlement WHERE rate_pct = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_settlement_period_3: %d rows', len(frame))
    return frame


def load_fleet_settlement_daily_4(conn, settlement_no: str) -> pd.DataFrame:
    """Read the fleet settlement rows for one settlement no and tidy the column types."""
    query = (
        "SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date "
        "FROM qnm.fleet_settlement WHERE settlement_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_settlement_daily_4: %d rows', len(frame))
    return frame


def load_fleet_settlement_delta(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet settlement rows for one sum insured and tidy the column types."""
    query = (
        "SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date "
        "FROM qnm.fleet_settlement WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_settlement_delta: %d rows', len(frame))
    return frame


def load_fleet_settlement_period_4(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet settlement rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date "
        "FROM qnm.fleet_settlement WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_settlement_period_4: %d rows', len(frame))
    return frame


def load_fleet_settlement_daily_5(conn, broker_ref: str) -> pd.DataFrame:
    """Read the fleet settlement rows for one broker ref and tidy the column types."""
    query = (
        "SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date "
        "FROM qnm.fleet_settlement WHERE broker_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_fleet_settlement_daily_5: %d rows', len(frame))
    return frame


def is_fleet_settlement_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet settlement re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


