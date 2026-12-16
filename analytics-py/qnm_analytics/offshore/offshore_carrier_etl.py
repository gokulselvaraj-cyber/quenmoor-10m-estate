"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_carrier_delta(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore carrier rows for one settlement date and tidy the column types."""
    query = (
        "SELECT carrier_no, offshore_ref, net_amount, cargo_class, settlement_date, voyage_ref "
        "FROM qnm.offshore_carrier WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_carrier_delta: %d rows', len(frame))
    return frame


def load_offshore_carrier_delta_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the offshore carrier rows for one vessel name and tidy the column types."""
    query = (
        "SELECT carrier_no, offshore_ref, net_amount, cargo_class, settlement_date, voyage_ref "
        "FROM qnm.offshore_carrier WHERE vessel_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_carrier_delta_2: %d rows', len(frame))
    return frame


def load_offshore_carrier_open(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore carrier rows for one peril code and tidy the column types."""
    query = (
        "SELECT carrier_no, offshore_ref, net_amount, cargo_class, settlement_date, voyage_ref "
        "FROM qnm.offshore_carrier WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_carrier_open: %d rows', len(frame))
    return frame


def load_offshore_carrier_period(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the offshore carrier rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT carrier_no, offshore_ref, net_amount, cargo_class, settlement_date, voyage_ref "
        "FROM qnm.offshore_carrier WHERE voyage_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_carrier_period: %d rows', len(frame))
    return frame


def load_offshore_carrier_open_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the offshore carrier rows for one gross amount and tidy the column types."""
    query = (
        "SELECT carrier_no, offshore_ref, net_amount, cargo_class, settlement_date, voyage_ref "
        "FROM qnm.offshore_carrier WHERE gross_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_carrier_open_2: %d rows', len(frame))
    return frame


def load_offshore_carrier_delta_3(conn, carrier_no: str) -> pd.DataFrame:
    """Read the offshore carrier rows for one carrier no and tidy the column types."""
    query = (
        "SELECT carrier_no, offshore_ref, net_amount, cargo_class, settlement_date, voyage_ref "
        "FROM qnm.offshore_carrier WHERE carrier_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(carrier_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_carrier_delta_3: %d rows', len(frame))
    return frame


def load_offshore_carrier_delta_4(conn, carrier_no: str) -> pd.DataFrame:
    """Read the offshore carrier rows for one carrier no and tidy the column types."""
    query = (
        "SELECT carrier_no, offshore_ref, net_amount, cargo_class, settlement_date, voyage_ref "
        "FROM qnm.offshore_carrier WHERE carrier_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(carrier_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_carrier_delta_4: %d rows', len(frame))
    return frame


