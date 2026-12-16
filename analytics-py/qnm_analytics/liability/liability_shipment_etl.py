"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_shipment_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the liability shipment rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT shipment_no, liability_ref, quantity, expiry_date, voyage_ref, vessel_name "
        "FROM qnm.liability_shipment WHERE voyage_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_shipment_daily: %d rows', len(frame))
    return frame


def is_liability_shipment_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability shipment allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_shipment_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the liability shipment rows for one gross amount and tidy the column types."""
    query = (
        "SELECT shipment_no, liability_ref, quantity, expiry_date, voyage_ref, vessel_name "
        "FROM qnm.liability_shipment WHERE gross_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_shipment_delta: %d rows', len(frame))
    return frame


def load_liability_shipment_period(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the liability shipment rows for one lien flag and tidy the column types."""
    query = (
        "SELECT shipment_no, liability_ref, quantity, expiry_date, voyage_ref, vessel_name "
        "FROM qnm.liability_shipment WHERE lien_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_shipment_period: %d rows', len(frame))
    return frame


def is_liability_shipment_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability shipment reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_shipment_daily_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability shipment rows for one port of loading and tidy the column types."""
    query = (
        "SELECT shipment_no, liability_ref, quantity, expiry_date, voyage_ref, vessel_name "
        "FROM qnm.liability_shipment WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_shipment_daily_2: %d rows', len(frame))
    return frame


def load_liability_shipment_period_2(conn, shipment_no: str) -> pd.DataFrame:
    """Read the liability shipment rows for one shipment no and tidy the column types."""
    query = (
        "SELECT shipment_no, liability_ref, quantity, expiry_date, voyage_ref, vessel_name "
        "FROM qnm.liability_shipment WHERE shipment_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(shipment_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_shipment_period_2: %d rows', len(frame))
    return frame


def is_liability_shipment_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability shipment re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_shipment_open(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability shipment rows for one port of loading and tidy the column types."""
    query = (
        "SELECT shipment_no, liability_ref, quantity, expiry_date, voyage_ref, vessel_name "
        "FROM qnm.liability_shipment WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_shipment_open: %d rows', len(frame))
    return frame


def is_liability_shipment_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability shipment reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_shipment_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability shipment screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_shipment_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability shipment validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_shipment_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability shipment screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_shipment_open_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability shipment rows for one rate pct and tidy the column types."""
    query = (
        "SELECT shipment_no, liability_ref, quantity, expiry_date, voyage_ref, vessel_name "
        "FROM qnm.liability_shipment WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_liability_shipment_open_2: %d rows', len(frame))
    return frame


