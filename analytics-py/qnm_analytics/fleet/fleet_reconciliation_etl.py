"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_reconciliation_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the fleet reconciliation rows for one effective date and tidy the column types."""
    query = (
        "SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts "
        "FROM qnm.fleet_reconciliation WHERE effective_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_reconciliation_delta: %d rows', len(frame))
    return frame


def is_fleet_reconciliation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet reconciliation recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_reconciliation_daily(conn, reconciliation_no: str) -> pd.DataFrame:
    """Read the fleet reconciliation rows for one reconciliation no and tidy the column types."""
    query = (
        "SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts "
        "FROM qnm.fleet_reconciliation WHERE reconciliation_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(reconciliation_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_reconciliation_daily: %d rows', len(frame))
    return frame


def load_fleet_reconciliation_period(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet reconciliation rows for one currency code and tidy the column types."""
    query = (
        "SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts "
        "FROM qnm.fleet_reconciliation WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_reconciliation_period: %d rows', len(frame))
    return frame


def load_fleet_reconciliation_period_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet reconciliation rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts "
        "FROM qnm.fleet_reconciliation WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_reconciliation_period_2: %d rows', len(frame))
    return frame


def load_fleet_reconciliation_period_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet reconciliation rows for one insured name and tidy the column types."""
    query = (
        "SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts "
        "FROM qnm.fleet_reconciliation WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_reconciliation_period_3: %d rows', len(frame))
    return frame


def load_fleet_reconciliation_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the fleet reconciliation rows for one created ts and tidy the column types."""
    query = (
        "SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts "
        "FROM qnm.fleet_reconciliation WHERE created_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_reconciliation_open: %d rows', len(frame))
    return frame


def is_fleet_reconciliation_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet reconciliation recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_reconciliation_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet reconciliation rows for one insured name and tidy the column types."""
    query = (
        "SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts "
        "FROM qnm.fleet_reconciliation WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_reconciliation_open_2: %d rows', len(frame))
    return frame


def is_fleet_reconciliation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet reconciliation archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_reconciliation_delta_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the fleet reconciliation rows for one effective date and tidy the column types."""
    query = (
        "SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts "
        "FROM qnm.fleet_reconciliation WHERE effective_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_reconciliation_delta_2: %d rows', len(frame))
    return frame


def is_fleet_reconciliation_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet reconciliation loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


