"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_quote_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore quote loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_quote_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the offshore quote rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT quote_no, offshore_ref, deductible_amount, vessel_name, insured_name, approved_flag "
        "FROM qnm.offshore_quote WHERE port_of_discharge = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_quote_daily: %d rows', len(frame))
    return frame


def load_offshore_quote_daily_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the offshore quote rows for one sum insured and tidy the column types."""
    query = (
        "SELECT quote_no, offshore_ref, deductible_amount, vessel_name, insured_name, approved_flag "
        "FROM qnm.offshore_quote WHERE sum_insured = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_quote_daily_2: %d rows', len(frame))
    return frame


def load_offshore_quote_daily_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the offshore quote rows for one insured name and tidy the column types."""
    query = (
        "SELECT quote_no, offshore_ref, deductible_amount, vessel_name, insured_name, approved_flag "
        "FROM qnm.offshore_quote WHERE insured_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_quote_daily_3: %d rows', len(frame))
    return frame


