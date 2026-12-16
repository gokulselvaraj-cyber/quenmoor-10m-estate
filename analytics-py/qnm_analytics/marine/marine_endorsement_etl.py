"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_endorsement_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine endorsement rows for one expiry date and tidy the column types."""
    query = (
        "SELECT endorsement_no, marine_ref, lien_flag, rate_pct, treaty_ref, expiry_date "
        "FROM qnm.marine_endorsement WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_endorsement_delta: %d rows', len(frame))
    return frame


def load_marine_endorsement_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the marine endorsement rows for one broker ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, marine_ref, lien_flag, rate_pct, treaty_ref, expiry_date "
        "FROM qnm.marine_endorsement WHERE broker_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_endorsement_period: %d rows', len(frame))
    return frame


def load_marine_endorsement_period_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine endorsement rows for one expiry date and tidy the column types."""
    query = (
        "SELECT endorsement_no, marine_ref, lien_flag, rate_pct, treaty_ref, expiry_date "
        "FROM qnm.marine_endorsement WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_endorsement_period_2: %d rows', len(frame))
    return frame


def load_marine_endorsement_period_3(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine endorsement rows for one marine ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, marine_ref, lien_flag, rate_pct, treaty_ref, expiry_date "
        "FROM qnm.marine_endorsement WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_endorsement_period_3: %d rows', len(frame))
    return frame


def load_marine_endorsement_open(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine endorsement rows for one marine ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, marine_ref, lien_flag, rate_pct, treaty_ref, expiry_date "
        "FROM qnm.marine_endorsement WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_endorsement_open: %d rows', len(frame))
    return frame


def load_marine_endorsement_period_4(conn, broker_ref: str) -> pd.DataFrame:
    """Read the marine endorsement rows for one broker ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, marine_ref, lien_flag, rate_pct, treaty_ref, expiry_date "
        "FROM qnm.marine_endorsement WHERE broker_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_endorsement_period_4: %d rows', len(frame))
    return frame


def load_marine_endorsement_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the marine endorsement rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, marine_ref, lien_flag, rate_pct, treaty_ref, expiry_date "
        "FROM qnm.marine_endorsement WHERE treaty_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_endorsement_daily: %d rows', len(frame))
    return frame


