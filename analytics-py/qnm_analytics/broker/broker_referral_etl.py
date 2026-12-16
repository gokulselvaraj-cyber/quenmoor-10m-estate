"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_referral_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker referral rows for one contact email and tidy the column types."""
    query = (
        "SELECT referral_no, broker_ref, net_amount, created_ts, line_count, insured_name "
        "FROM qnm.broker_referral WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_referral_period: %d rows', len(frame))
    return frame


def load_broker_referral_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the broker referral rows for one status code and tidy the column types."""
    query = (
        "SELECT referral_no, broker_ref, net_amount, created_ts, line_count, insured_name "
        "FROM qnm.broker_referral WHERE status_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_referral_delta: %d rows', len(frame))
    return frame


def load_broker_referral_open(conn, expiry_date: date) -> pd.DataFrame:
    """Read the broker referral rows for one expiry date and tidy the column types."""
    query = (
        "SELECT referral_no, broker_ref, net_amount, created_ts, line_count, insured_name "
        "FROM qnm.broker_referral WHERE expiry_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_referral_open: %d rows', len(frame))
    return frame


def load_broker_referral_delta_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the broker referral rows for one created ts and tidy the column types."""
    query = (
        "SELECT referral_no, broker_ref, net_amount, created_ts, line_count, insured_name "
        "FROM qnm.broker_referral WHERE created_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_referral_delta_2: %d rows', len(frame))
    return frame


def load_broker_referral_period_2(conn, referral_no: str) -> pd.DataFrame:
    """Read the broker referral rows for one referral no and tidy the column types."""
    query = (
        "SELECT referral_no, broker_ref, net_amount, created_ts, line_count, insured_name "
        "FROM qnm.broker_referral WHERE referral_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(referral_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_referral_period_2: %d rows', len(frame))
    return frame


