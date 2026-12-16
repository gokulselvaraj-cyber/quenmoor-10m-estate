"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_shipment_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the offshore shipment rows for one port of loading and tidy the column types."""
    query = (
        "SELECT shipment_no, offshore_ref, updated_ts, remarks, currency_code, line_count "
        "FROM qnm.offshore_shipment WHERE port_of_loading = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_shipment_period: %d rows', len(frame))
    return frame


def load_offshore_shipment_daily(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore shipment rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT shipment_no, offshore_ref, updated_ts, remarks, currency_code, line_count "
        "FROM qnm.offshore_shipment WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_shipment_daily: %d rows', len(frame))
    return frame


def is_offshore_shipment_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore shipment extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_shipment_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore shipment extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_shipment_open(conn, remarks: str) -> pd.DataFrame:
    """Read the offshore shipment rows for one remarks and tidy the column types."""
    query = (
        "SELECT shipment_no, offshore_ref, updated_ts, remarks, currency_code, line_count "
        "FROM qnm.offshore_shipment WHERE remarks = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_shipment_open: %d rows', len(frame))
    return frame


def is_offshore_shipment_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore shipment allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_shipment_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore shipment extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_shipment_delta(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore shipment rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT shipment_no, offshore_ref, updated_ts, remarks, currency_code, line_count "
        "FROM qnm.offshore_shipment WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_shipment_delta: %d rows', len(frame))
    return frame


def load_offshore_shipment_delta_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore shipment rows for one broker ref and tidy the column types."""
    query = (
        "SELECT shipment_no, offshore_ref, updated_ts, remarks, currency_code, line_count "
        "FROM qnm.offshore_shipment WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_shipment_delta_2: %d rows', len(frame))
    return frame


def load_offshore_shipment_daily_2(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore shipment rows for one line count and tidy the column types."""
    query = (
        "SELECT shipment_no, offshore_ref, updated_ts, remarks, currency_code, line_count "
        "FROM qnm.offshore_shipment WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_shipment_daily_2: %d rows', len(frame))
    return frame


def load_offshore_shipment_open_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore shipment rows for one broker ref and tidy the column types."""
    query = (
        "SELECT shipment_no, offshore_ref, updated_ts, remarks, currency_code, line_count "
        "FROM qnm.offshore_shipment WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_shipment_open_2: %d rows', len(frame))
    return frame


def is_offshore_shipment_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore shipment validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_shipment_delta_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore shipment rows for one settlement date and tidy the column types."""
    query = (
        "SELECT shipment_no, offshore_ref, updated_ts, remarks, currency_code, line_count "
        "FROM qnm.offshore_shipment WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_shipment_delta_3: %d rows', len(frame))
    return frame


def load_offshore_shipment_period_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the offshore shipment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT shipment_no, offshore_ref, updated_ts, remarks, currency_code, line_count "
        "FROM qnm.offshore_shipment WHERE cargo_class = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_shipment_period_2: %d rows', len(frame))
    return frame


