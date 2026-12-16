"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_binder_delta(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the offshore binder rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT binder_no, offshore_ref, line_count, gross_weight_kg, insured_name, port_of_discharge "
        "FROM qnm.offshore_binder WHERE reserve_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_binder_delta: %d rows', len(frame))
    return frame


def load_offshore_binder_period(conn, binder_no: str) -> pd.DataFrame:
    """Read the offshore binder rows for one binder no and tidy the column types."""
    query = (
        "SELECT binder_no, offshore_ref, line_count, gross_weight_kg, insured_name, port_of_discharge "
        "FROM qnm.offshore_binder WHERE binder_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(binder_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_binder_period: %d rows', len(frame))
    return frame


def load_offshore_binder_delta_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the offshore binder rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT binder_no, offshore_ref, line_count, gross_weight_kg, insured_name, port_of_discharge "
        "FROM qnm.offshore_binder WHERE port_of_discharge = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_binder_delta_2: %d rows', len(frame))
    return frame


def load_offshore_binder_daily(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore binder rows for one peril code and tidy the column types."""
    query = (
        "SELECT binder_no, offshore_ref, line_count, gross_weight_kg, insured_name, port_of_discharge "
        "FROM qnm.offshore_binder WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_binder_daily: %d rows', len(frame))
    return frame


def load_offshore_binder_daily_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore binder rows for one peril code and tidy the column types."""
    query = (
        "SELECT binder_no, offshore_ref, line_count, gross_weight_kg, insured_name, port_of_discharge "
        "FROM qnm.offshore_binder WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_binder_daily_2: %d rows', len(frame))
    return frame


def load_offshore_binder_daily_3(conn, priority: int) -> pd.DataFrame:
    """Read the offshore binder rows for one priority and tidy the column types."""
    query = (
        "SELECT binder_no, offshore_ref, line_count, gross_weight_kg, insured_name, port_of_discharge "
        "FROM qnm.offshore_binder WHERE priority = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_binder_daily_3: %d rows', len(frame))
    return frame


def load_offshore_binder_daily_4(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the offshore binder rows for one port of loading and tidy the column types."""
    query = (
        "SELECT binder_no, offshore_ref, line_count, gross_weight_kg, insured_name, port_of_discharge "
        "FROM qnm.offshore_binder WHERE port_of_loading = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_binder_daily_4: %d rows', len(frame))
    return frame


def is_offshore_binder_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore binder extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_binder_delta_3(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the offshore binder rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT binder_no, offshore_ref, line_count, gross_weight_kg, insured_name, port_of_discharge "
        "FROM qnm.offshore_binder WHERE reserve_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_binder_delta_3: %d rows', len(frame))
    return frame


