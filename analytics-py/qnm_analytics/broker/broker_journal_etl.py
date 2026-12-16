"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_journal_open(conn, container_count: int) -> pd.DataFrame:
    """Read the broker journal rows for one container count and tidy the column types."""
    query = (
        "SELECT journal_no, broker_ref, insured_name, treaty_ref, gross_weight_kg, lien_flag "
        "FROM qnm.broker_journal WHERE container_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_broker_journal_open: %d rows', len(frame))
    return frame


def load_broker_journal_period(conn, journal_no: str) -> pd.DataFrame:
    """Read the broker journal rows for one journal no and tidy the column types."""
    query = (
        "SELECT journal_no, broker_ref, insured_name, treaty_ref, gross_weight_kg, lien_flag "
        "FROM qnm.broker_journal WHERE journal_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(journal_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_broker_journal_period: %d rows', len(frame))
    return frame


def load_broker_journal_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the broker journal rows for one insured name and tidy the column types."""
    query = (
        "SELECT journal_no, broker_ref, insured_name, treaty_ref, gross_weight_kg, lien_flag "
        "FROM qnm.broker_journal WHERE insured_name = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_broker_journal_daily: %d rows', len(frame))
    return frame


def load_broker_journal_period_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the broker journal rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT journal_no, broker_ref, insured_name, treaty_ref, gross_weight_kg, lien_flag "
        "FROM qnm.broker_journal WHERE reserve_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_broker_journal_period_2: %d rows', len(frame))
    return frame


def is_broker_journal_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker journal loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


