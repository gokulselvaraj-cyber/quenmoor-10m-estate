"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_manifest_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the broker manifest rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT manifest_no, broker_ref, gross_weight_kg, voyage_ref, cancelled_flag, rate_pct "
        "FROM qnm.broker_manifest WHERE gross_weight_kg = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_manifest_period: %d rows', len(frame))
    return frame


def load_broker_manifest_open(conn, peril_code: str) -> pd.DataFrame:
    """Read the broker manifest rows for one peril code and tidy the column types."""
    query = (
        "SELECT manifest_no, broker_ref, gross_weight_kg, voyage_ref, cancelled_flag, rate_pct "
        "FROM qnm.broker_manifest WHERE peril_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_manifest_open: %d rows', len(frame))
    return frame


def load_broker_manifest_period_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the broker manifest rows for one rate pct and tidy the column types."""
    query = (
        "SELECT manifest_no, broker_ref, gross_weight_kg, voyage_ref, cancelled_flag, rate_pct "
        "FROM qnm.broker_manifest WHERE rate_pct = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_manifest_period_2: %d rows', len(frame))
    return frame


def load_broker_manifest_period_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the broker manifest rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT manifest_no, broker_ref, gross_weight_kg, voyage_ref, cancelled_flag, rate_pct "
        "FROM qnm.broker_manifest WHERE voyage_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_manifest_period_3: %d rows', len(frame))
    return frame


def load_broker_manifest_period_4(conn, manifest_no: str) -> pd.DataFrame:
    """Read the broker manifest rows for one manifest no and tidy the column types."""
    query = (
        "SELECT manifest_no, broker_ref, gross_weight_kg, voyage_ref, cancelled_flag, rate_pct "
        "FROM qnm.broker_manifest WHERE manifest_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(manifest_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_manifest_period_4: %d rows', len(frame))
    return frame


def load_broker_manifest_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker manifest rows for one broker ref and tidy the column types."""
    query = (
        "SELECT manifest_no, broker_ref, gross_weight_kg, voyage_ref, cancelled_flag, rate_pct "
        "FROM qnm.broker_manifest WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_manifest_daily: %d rows', len(frame))
    return frame


def load_broker_manifest_delta(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker manifest rows for one contact email and tidy the column types."""
    query = (
        "SELECT manifest_no, broker_ref, gross_weight_kg, voyage_ref, cancelled_flag, rate_pct "
        "FROM qnm.broker_manifest WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_manifest_delta: %d rows', len(frame))
    return frame


def load_broker_manifest_delta_2(conn, container_count: int) -> pd.DataFrame:
    """Read the broker manifest rows for one container count and tidy the column types."""
    query = (
        "SELECT manifest_no, broker_ref, gross_weight_kg, voyage_ref, cancelled_flag, rate_pct "
        "FROM qnm.broker_manifest WHERE container_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_manifest_delta_2: %d rows', len(frame))
    return frame


