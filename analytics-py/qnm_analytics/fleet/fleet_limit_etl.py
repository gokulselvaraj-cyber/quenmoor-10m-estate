"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_limit_daily(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet limit rows for one currency code and tidy the column types."""
    query = (
        "SELECT limit_no, fleet_ref, cargo_class, insured_name, treaty_ref, settlement_date "
        "FROM qnm.fleet_limit WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_limit_daily: %d rows', len(frame))
    return frame


def load_fleet_limit_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet limit rows for one insured name and tidy the column types."""
    query = (
        "SELECT limit_no, fleet_ref, cargo_class, insured_name, treaty_ref, settlement_date "
        "FROM qnm.fleet_limit WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_limit_delta: %d rows', len(frame))
    return frame


def load_fleet_limit_delta_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the fleet limit rows for one settlement date and tidy the column types."""
    query = (
        "SELECT limit_no, fleet_ref, cargo_class, insured_name, treaty_ref, settlement_date "
        "FROM qnm.fleet_limit WHERE settlement_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_limit_delta_2: %d rows', len(frame))
    return frame


def load_fleet_limit_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet limit rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT limit_no, fleet_ref, cargo_class, insured_name, treaty_ref, settlement_date "
        "FROM qnm.fleet_limit WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_limit_period: %d rows', len(frame))
    return frame


def load_fleet_limit_delta_3(conn, country_code: str) -> pd.DataFrame:
    """Read the fleet limit rows for one country code and tidy the column types."""
    query = (
        "SELECT limit_no, fleet_ref, cargo_class, insured_name, treaty_ref, settlement_date "
        "FROM qnm.fleet_limit WHERE country_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_limit_delta_3: %d rows', len(frame))
    return frame


