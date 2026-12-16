"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_excess_period(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the broker excess rows for one lien flag and tidy the column types."""
    query = (
        "SELECT excess_no, broker_ref, deductible_amount, created_ts, net_amount, contact_email "
        "FROM qnm.broker_excess WHERE lien_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_broker_excess_period: %d rows', len(frame))
    return frame


def load_broker_excess_period_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the broker excess rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT excess_no, broker_ref, deductible_amount, created_ts, net_amount, contact_email "
        "FROM qnm.broker_excess WHERE reserve_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_broker_excess_period_2: %d rows', len(frame))
    return frame


def load_broker_excess_period_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker excess rows for one contact email and tidy the column types."""
    query = (
        "SELECT excess_no, broker_ref, deductible_amount, created_ts, net_amount, contact_email "
        "FROM qnm.broker_excess WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_broker_excess_period_3: %d rows', len(frame))
    return frame


