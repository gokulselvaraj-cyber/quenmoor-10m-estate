"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_depot_delta(conn, depot_no: str) -> pd.DataFrame:
    """Read the reinsurance depot rows for one depot no and tidy the column types."""
    query = (
        "SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge "
        "FROM qnm.reinsurance_depot WHERE depot_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(depot_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_depot_delta: %d rows', len(frame))
    return frame


def load_reinsurance_depot_period(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance depot rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge "
        "FROM qnm.reinsurance_depot WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_depot_period: %d rows', len(frame))
    return frame


def load_reinsurance_depot_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance depot rows for one lien flag and tidy the column types."""
    query = (
        "SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge "
        "FROM qnm.reinsurance_depot WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_depot_daily: %d rows', len(frame))
    return frame


def is_reinsurance_depot_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance depot screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_depot_period_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the reinsurance depot rows for one effective date and tidy the column types."""
    query = (
        "SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge "
        "FROM qnm.reinsurance_depot WHERE effective_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_depot_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_depot_daily_2(conn, remarks: str) -> pd.DataFrame:
    """Read the reinsurance depot rows for one remarks and tidy the column types."""
    query = (
        "SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge "
        "FROM qnm.reinsurance_depot WHERE remarks = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_depot_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_depot_delta_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the reinsurance depot rows for one vessel name and tidy the column types."""
    query = (
        "SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge "
        "FROM qnm.reinsurance_depot WHERE vessel_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_depot_delta_2: %d rows', len(frame))
    return frame


def load_reinsurance_depot_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the reinsurance depot rows for one effective date and tidy the column types."""
    query = (
        "SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge "
        "FROM qnm.reinsurance_depot WHERE effective_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_depot_open: %d rows', len(frame))
    return frame


def load_reinsurance_depot_open_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance depot rows for one created ts and tidy the column types."""
    query = (
        "SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge "
        "FROM qnm.reinsurance_depot WHERE created_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_depot_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_depot_delta_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the reinsurance depot rows for one vessel name and tidy the column types."""
    query = (
        "SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge "
        "FROM qnm.reinsurance_depot WHERE vessel_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_depot_delta_3: %d rows', len(frame))
    return frame


