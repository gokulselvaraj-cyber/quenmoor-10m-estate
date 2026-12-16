"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_shipment_daily(conn, cargo_class: str) -> pd.DataFrame:
    """Read the inland shipment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT shipment_no, inland_ref, lien_flag, priority, broker_ref, cargo_class "
        "FROM qnm.inland_shipment WHERE cargo_class = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_inland_shipment_daily: %d rows', len(frame))
    return frame


def load_inland_shipment_period(conn, country_code: str) -> pd.DataFrame:
    """Read the inland shipment rows for one country code and tidy the column types."""
    query = (
        "SELECT shipment_no, inland_ref, lien_flag, priority, broker_ref, cargo_class "
        "FROM qnm.inland_shipment WHERE country_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_inland_shipment_period: %d rows', len(frame))
    return frame


def is_inland_shipment_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland shipment re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_shipment_period_2(conn, quantity: int) -> pd.DataFrame:
    """Read the inland shipment rows for one quantity and tidy the column types."""
    query = (
        "SELECT shipment_no, inland_ref, lien_flag, priority, broker_ref, cargo_class "
        "FROM qnm.inland_shipment WHERE quantity = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_inland_shipment_period_2: %d rows', len(frame))
    return frame


def is_inland_shipment_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland shipment extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_shipment_daily_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland shipment rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT shipment_no, inland_ref, lien_flag, priority, broker_ref, cargo_class "
        "FROM qnm.inland_shipment WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_inland_shipment_daily_2: %d rows', len(frame))
    return frame


def is_inland_shipment_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland shipment allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_shipment_period_3(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the inland shipment rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT shipment_no, inland_ref, lien_flag, priority, broker_ref, cargo_class "
        "FROM qnm.inland_shipment WHERE port_of_discharge = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_inland_shipment_period_3: %d rows', len(frame))
    return frame


def load_inland_shipment_open(conn, shipment_no: str) -> pd.DataFrame:
    """Read the inland shipment rows for one shipment no and tidy the column types."""
    query = (
        "SELECT shipment_no, inland_ref, lien_flag, priority, broker_ref, cargo_class "
        "FROM qnm.inland_shipment WHERE shipment_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(shipment_no,))
    log.info('load_inland_shipment_open: %d rows', len(frame))
    return frame


