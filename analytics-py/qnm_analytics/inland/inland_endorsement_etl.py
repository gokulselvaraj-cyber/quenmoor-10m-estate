"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_endorsement_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland endorsement rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, inland_ref, created_ts, net_amount, lien_flag, expiry_date "
        "FROM qnm.inland_endorsement WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_endorsement_open: %d rows', len(frame))
    return frame


def load_inland_endorsement_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the inland endorsement rows for one effective date and tidy the column types."""
    query = (
        "SELECT endorsement_no, inland_ref, created_ts, net_amount, lien_flag, expiry_date "
        "FROM qnm.inland_endorsement WHERE effective_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_endorsement_period: %d rows', len(frame))
    return frame


def is_inland_endorsement_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland endorsement extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_endorsement_delta(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland endorsement rows for one lien flag and tidy the column types."""
    query = (
        "SELECT endorsement_no, inland_ref, created_ts, net_amount, lien_flag, expiry_date "
        "FROM qnm.inland_endorsement WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_endorsement_delta: %d rows', len(frame))
    return frame


def is_inland_endorsement_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland endorsement archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_endorsement_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the inland endorsement rows for one expiry date and tidy the column types."""
    query = (
        "SELECT endorsement_no, inland_ref, created_ts, net_amount, lien_flag, expiry_date "
        "FROM qnm.inland_endorsement WHERE expiry_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_endorsement_daily: %d rows', len(frame))
    return frame


def load_inland_endorsement_daily_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the inland endorsement rows for one rate pct and tidy the column types."""
    query = (
        "SELECT endorsement_no, inland_ref, created_ts, net_amount, lien_flag, expiry_date "
        "FROM qnm.inland_endorsement WHERE rate_pct = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_endorsement_daily_2: %d rows', len(frame))
    return frame


def load_inland_endorsement_period_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the inland endorsement rows for one net amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, inland_ref, created_ts, net_amount, lien_flag, expiry_date "
        "FROM qnm.inland_endorsement WHERE net_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_endorsement_period_2: %d rows', len(frame))
    return frame


def load_inland_endorsement_delta_2(conn, endorsement_no: str) -> pd.DataFrame:
    """Read the inland endorsement rows for one endorsement no and tidy the column types."""
    query = (
        "SELECT endorsement_no, inland_ref, created_ts, net_amount, lien_flag, expiry_date "
        "FROM qnm.inland_endorsement WHERE endorsement_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(endorsement_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_endorsement_delta_2: %d rows', len(frame))
    return frame


def load_inland_endorsement_daily_3(conn, container_count: int) -> pd.DataFrame:
    """Read the inland endorsement rows for one container count and tidy the column types."""
    query = (
        "SELECT endorsement_no, inland_ref, created_ts, net_amount, lien_flag, expiry_date "
        "FROM qnm.inland_endorsement WHERE container_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_endorsement_daily_3: %d rows', len(frame))
    return frame


def load_inland_endorsement_open_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the inland endorsement rows for one created ts and tidy the column types."""
    query = (
        "SELECT endorsement_no, inland_ref, created_ts, net_amount, lien_flag, expiry_date "
        "FROM qnm.inland_endorsement WHERE created_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_endorsement_open_2: %d rows', len(frame))
    return frame


