"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_journal_open(conn, created_by: str) -> pd.DataFrame:
    """Read the inland journal rows for one created by and tidy the column types."""
    query = (
        "SELECT journal_no, inland_ref, effective_date, surveyor_ref, cargo_class, net_amount "
        "FROM qnm.inland_journal WHERE created_by = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_journal_open: %d rows', len(frame))
    return frame


def load_inland_journal_open_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the inland journal rows for one broker ref and tidy the column types."""
    query = (
        "SELECT journal_no, inland_ref, effective_date, surveyor_ref, cargo_class, net_amount "
        "FROM qnm.inland_journal WHERE broker_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_journal_open_2: %d rows', len(frame))
    return frame


def load_inland_journal_open_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the inland journal rows for one net amount and tidy the column types."""
    query = (
        "SELECT journal_no, inland_ref, effective_date, surveyor_ref, cargo_class, net_amount "
        "FROM qnm.inland_journal WHERE net_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_journal_open_3: %d rows', len(frame))
    return frame


def load_inland_journal_period(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the inland journal rows for one approved flag and tidy the column types."""
    query = (
        "SELECT journal_no, inland_ref, effective_date, surveyor_ref, cargo_class, net_amount "
        "FROM qnm.inland_journal WHERE approved_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_journal_period: %d rows', len(frame))
    return frame


def load_inland_journal_period_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the inland journal rows for one approved flag and tidy the column types."""
    query = (
        "SELECT journal_no, inland_ref, effective_date, surveyor_ref, cargo_class, net_amount "
        "FROM qnm.inland_journal WHERE approved_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_journal_period_2: %d rows', len(frame))
    return frame


def load_inland_journal_open_4(conn, journal_no: str) -> pd.DataFrame:
    """Read the inland journal rows for one journal no and tidy the column types."""
    query = (
        "SELECT journal_no, inland_ref, effective_date, surveyor_ref, cargo_class, net_amount "
        "FROM qnm.inland_journal WHERE journal_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(journal_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_journal_open_4: %d rows', len(frame))
    return frame


def load_inland_journal_period_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the inland journal rows for one net amount and tidy the column types."""
    query = (
        "SELECT journal_no, inland_ref, effective_date, surveyor_ref, cargo_class, net_amount "
        "FROM qnm.inland_journal WHERE net_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_journal_period_3: %d rows', len(frame))
    return frame


def load_inland_journal_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the inland journal rows for one net amount and tidy the column types."""
    query = (
        "SELECT journal_no, inland_ref, effective_date, surveyor_ref, cargo_class, net_amount "
        "FROM qnm.inland_journal WHERE net_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_journal_daily: %d rows', len(frame))
    return frame


def load_inland_journal_daily_2(conn, created_by: str) -> pd.DataFrame:
    """Read the inland journal rows for one created by and tidy the column types."""
    query = (
        "SELECT journal_no, inland_ref, effective_date, surveyor_ref, cargo_class, net_amount "
        "FROM qnm.inland_journal WHERE created_by = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_journal_daily_2: %d rows', len(frame))
    return frame


def load_inland_journal_period_4(conn, broker_ref: str) -> pd.DataFrame:
    """Read the inland journal rows for one broker ref and tidy the column types."""
    query = (
        "SELECT journal_no, inland_ref, effective_date, surveyor_ref, cargo_class, net_amount "
        "FROM qnm.inland_journal WHERE broker_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_journal_period_4: %d rows', len(frame))
    return frame


