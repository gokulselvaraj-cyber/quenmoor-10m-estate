"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_referral_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the cargo referral rows for one rate pct and tidy the column types."""
    query = (
        "SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name "
        "FROM qnm.cargo_referral WHERE rate_pct = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_referral_daily: %d rows', len(frame))
    return frame


def load_cargo_referral_delta(conn, referral_no: str) -> pd.DataFrame:
    """Read the cargo referral rows for one referral no and tidy the column types."""
    query = (
        "SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name "
        "FROM qnm.cargo_referral WHERE referral_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(referral_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_referral_delta: %d rows', len(frame))
    return frame


def load_cargo_referral_daily_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the cargo referral rows for one sum insured and tidy the column types."""
    query = (
        "SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name "
        "FROM qnm.cargo_referral WHERE sum_insured = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_referral_daily_2: %d rows', len(frame))
    return frame


def is_cargo_referral_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo referral allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_referral_daily_3(conn, remarks: str) -> pd.DataFrame:
    """Read the cargo referral rows for one remarks and tidy the column types."""
    query = (
        "SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name "
        "FROM qnm.cargo_referral WHERE remarks = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_referral_daily_3: %d rows', len(frame))
    return frame


def load_cargo_referral_open(conn, priority: int) -> pd.DataFrame:
    """Read the cargo referral rows for one priority and tidy the column types."""
    query = (
        "SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name "
        "FROM qnm.cargo_referral WHERE priority = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_referral_open: %d rows', len(frame))
    return frame


def load_cargo_referral_delta_2(conn, status_code: str) -> pd.DataFrame:
    """Read the cargo referral rows for one status code and tidy the column types."""
    query = (
        "SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name "
        "FROM qnm.cargo_referral WHERE status_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_referral_delta_2: %d rows', len(frame))
    return frame


def load_cargo_referral_delta_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the cargo referral rows for one lien flag and tidy the column types."""
    query = (
        "SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name "
        "FROM qnm.cargo_referral WHERE lien_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_referral_delta_3: %d rows', len(frame))
    return frame


def load_cargo_referral_daily_4(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo referral rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT referral_no, cargo_ref, priority, remarks, updated_ts, insured_name "
        "FROM qnm.cargo_referral WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_referral_daily_4: %d rows', len(frame))
    return frame


