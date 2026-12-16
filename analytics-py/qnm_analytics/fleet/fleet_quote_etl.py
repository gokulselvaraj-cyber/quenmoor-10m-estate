"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_quote_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the fleet quote rows for one tax amount and tidy the column types."""
    query = (
        "SELECT quote_no, fleet_ref, line_count, gross_weight_kg, updated_ts, created_ts "
        "FROM qnm.fleet_quote WHERE tax_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_quote_delta: %d rows', len(frame))
    return frame


def load_fleet_quote_open(conn, quote_no: str) -> pd.DataFrame:
    """Read the fleet quote rows for one quote no and tidy the column types."""
    query = (
        "SELECT quote_no, fleet_ref, line_count, gross_weight_kg, updated_ts, created_ts "
        "FROM qnm.fleet_quote WHERE quote_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quote_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_quote_open: %d rows', len(frame))
    return frame


def load_fleet_quote_open_2(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet quote rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT quote_no, fleet_ref, line_count, gross_weight_kg, updated_ts, created_ts "
        "FROM qnm.fleet_quote WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_quote_open_2: %d rows', len(frame))
    return frame


def load_fleet_quote_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the fleet quote rows for one tax amount and tidy the column types."""
    query = (
        "SELECT quote_no, fleet_ref, line_count, gross_weight_kg, updated_ts, created_ts "
        "FROM qnm.fleet_quote WHERE tax_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_quote_daily: %d rows', len(frame))
    return frame


def is_fleet_quote_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet quote reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_quote_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet quote enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_quote_open_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the fleet quote rows for one lien flag and tidy the column types."""
    query = (
        "SELECT quote_no, fleet_ref, line_count, gross_weight_kg, updated_ts, created_ts "
        "FROM qnm.fleet_quote WHERE lien_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_quote_open_3: %d rows', len(frame))
    return frame


def load_fleet_quote_daily_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the fleet quote rows for one updated ts and tidy the column types."""
    query = (
        "SELECT quote_no, fleet_ref, line_count, gross_weight_kg, updated_ts, created_ts "
        "FROM qnm.fleet_quote WHERE updated_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_quote_daily_2: %d rows', len(frame))
    return frame


def load_fleet_quote_daily_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the fleet quote rows for one updated ts and tidy the column types."""
    query = (
        "SELECT quote_no, fleet_ref, line_count, gross_weight_kg, updated_ts, created_ts "
        "FROM qnm.fleet_quote WHERE updated_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_quote_daily_3: %d rows', len(frame))
    return frame


def load_fleet_quote_delta_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the fleet quote rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT quote_no, fleet_ref, line_count, gross_weight_kg, updated_ts, created_ts "
        "FROM qnm.fleet_quote WHERE gross_weight_kg = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_quote_delta_2: %d rows', len(frame))
    return frame


def load_fleet_quote_delta_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the fleet quote rows for one tax amount and tidy the column types."""
    query = (
        "SELECT quote_no, fleet_ref, line_count, gross_weight_kg, updated_ts, created_ts "
        "FROM qnm.fleet_quote WHERE tax_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_quote_delta_3: %d rows', len(frame))
    return frame


def is_fleet_quote_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet quote allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_quote_daily_4(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the fleet quote rows for one lien flag and tidy the column types."""
    query = (
        "SELECT quote_no, fleet_ref, line_count, gross_weight_kg, updated_ts, created_ts "
        "FROM qnm.fleet_quote WHERE lien_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_quote_daily_4: %d rows', len(frame))
    return frame


