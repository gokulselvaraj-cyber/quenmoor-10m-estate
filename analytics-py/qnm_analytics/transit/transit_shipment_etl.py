"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_shipment_daily(conn, vessel_name: str) -> pd.DataFrame:
    """Read the transit shipment rows for one vessel name and tidy the column types."""
    query = (
        "SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct "
        "FROM qnm.transit_shipment WHERE vessel_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_shipment_daily: %d rows', len(frame))
    return frame


def load_transit_shipment_open(conn, expiry_date: date) -> pd.DataFrame:
    """Read the transit shipment rows for one expiry date and tidy the column types."""
    query = (
        "SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct "
        "FROM qnm.transit_shipment WHERE expiry_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_shipment_open: %d rows', len(frame))
    return frame


def load_transit_shipment_open_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit shipment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct "
        "FROM qnm.transit_shipment WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_shipment_open_2: %d rows', len(frame))
    return frame


def load_transit_shipment_delta(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the transit shipment rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct "
        "FROM qnm.transit_shipment WHERE deductible_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_shipment_delta: %d rows', len(frame))
    return frame


def load_transit_shipment_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit shipment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct "
        "FROM qnm.transit_shipment WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_shipment_period: %d rows', len(frame))
    return frame


def is_transit_shipment_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit shipment re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_shipment_period_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the transit shipment rows for one vessel name and tidy the column types."""
    query = (
        "SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct "
        "FROM qnm.transit_shipment WHERE vessel_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_shipment_period_2: %d rows', len(frame))
    return frame


def load_transit_shipment_open_3(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the transit shipment rows for one sum insured and tidy the column types."""
    query = (
        "SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct "
        "FROM qnm.transit_shipment WHERE sum_insured = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_shipment_open_3: %d rows', len(frame))
    return frame


def load_transit_shipment_delta_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit shipment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct "
        "FROM qnm.transit_shipment WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_shipment_delta_2: %d rows', len(frame))
    return frame


def load_transit_shipment_daily_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit shipment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct "
        "FROM qnm.transit_shipment WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_shipment_daily_2: %d rows', len(frame))
    return frame


def load_transit_shipment_period_3(conn, shipment_no: str) -> pd.DataFrame:
    """Read the transit shipment rows for one shipment no and tidy the column types."""
    query = (
        "SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct "
        "FROM qnm.transit_shipment WHERE shipment_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(shipment_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_shipment_period_3: %d rows', len(frame))
    return frame


