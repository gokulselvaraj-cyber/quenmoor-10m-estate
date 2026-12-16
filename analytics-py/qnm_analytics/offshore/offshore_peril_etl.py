"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_peril_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore peril recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_peril_period(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the offshore peril rows for one approved flag and tidy the column types."""
    query = (
        "SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg "
        "FROM qnm.offshore_peril WHERE approved_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_peril_period: %d rows', len(frame))
    return frame


def load_offshore_peril_period_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the offshore peril rows for one updated ts and tidy the column types."""
    query = (
        "SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg "
        "FROM qnm.offshore_peril WHERE updated_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_peril_period_2: %d rows', len(frame))
    return frame


def is_offshore_peril_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore peril recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_peril_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the offshore peril rows for one sum insured and tidy the column types."""
    query = (
        "SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg "
        "FROM qnm.offshore_peril WHERE sum_insured = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_peril_daily: %d rows', len(frame))
    return frame


def load_offshore_peril_delta(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore peril rows for one settlement date and tidy the column types."""
    query = (
        "SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg "
        "FROM qnm.offshore_peril WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_peril_delta: %d rows', len(frame))
    return frame


def load_offshore_peril_open(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the offshore peril rows for one port of loading and tidy the column types."""
    query = (
        "SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg "
        "FROM qnm.offshore_peril WHERE port_of_loading = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_peril_open: %d rows', len(frame))
    return frame


def load_offshore_peril_open_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the offshore peril rows for one sum insured and tidy the column types."""
    query = (
        "SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg "
        "FROM qnm.offshore_peril WHERE sum_insured = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_peril_open_2: %d rows', len(frame))
    return frame


def load_offshore_peril_period_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the offshore peril rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg "
        "FROM qnm.offshore_peril WHERE cancelled_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_peril_period_3: %d rows', len(frame))
    return frame


def load_offshore_peril_daily_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the offshore peril rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg "
        "FROM qnm.offshore_peril WHERE surveyor_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_peril_daily_2: %d rows', len(frame))
    return frame


def load_offshore_peril_delta_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore peril rows for one settlement date and tidy the column types."""
    query = (
        "SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg "
        "FROM qnm.offshore_peril WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_peril_delta_2: %d rows', len(frame))
    return frame


def load_offshore_peril_daily_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore peril rows for one settlement date and tidy the column types."""
    query = (
        "SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg "
        "FROM qnm.offshore_peril WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_peril_daily_3: %d rows', len(frame))
    return frame


