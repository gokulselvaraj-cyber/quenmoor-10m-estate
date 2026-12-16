"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_renewal_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the marine renewal rows for one insured name and tidy the column types."""
    query = (
        "SELECT renewal_no, marine_ref, created_ts, gross_amount, broker_ref, lien_flag "
        "FROM qnm.marine_renewal WHERE insured_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_renewal_daily: %d rows', len(frame))
    return frame


def load_marine_renewal_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the marine renewal rows for one gross amount and tidy the column types."""
    query = (
        "SELECT renewal_no, marine_ref, created_ts, gross_amount, broker_ref, lien_flag "
        "FROM qnm.marine_renewal WHERE gross_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_renewal_delta: %d rows', len(frame))
    return frame


def load_marine_renewal_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the marine renewal rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT renewal_no, marine_ref, created_ts, gross_amount, broker_ref, lien_flag "
        "FROM qnm.marine_renewal WHERE port_of_discharge = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_renewal_period: %d rows', len(frame))
    return frame


def load_marine_renewal_daily_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the marine renewal rows for one lien flag and tidy the column types."""
    query = (
        "SELECT renewal_no, marine_ref, created_ts, gross_amount, broker_ref, lien_flag "
        "FROM qnm.marine_renewal WHERE lien_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_renewal_daily_2: %d rows', len(frame))
    return frame


