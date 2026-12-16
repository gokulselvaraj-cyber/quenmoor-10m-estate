"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_treaty_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull treaty rows for one insured name and tidy the column types."""
    query = (
        "SELECT treaty_no, hull_ref, sum_insured, settlement_date, peril_code, port_of_loading "
        "FROM qnm.hull_treaty WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_treaty_period: %d rows', len(frame))
    return frame


def load_hull_treaty_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the hull treaty rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT treaty_no, hull_ref, sum_insured, settlement_date, peril_code, port_of_loading "
        "FROM qnm.hull_treaty WHERE reserve_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_treaty_open: %d rows', len(frame))
    return frame


def load_hull_treaty_open_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull treaty rows for one sum insured and tidy the column types."""
    query = (
        "SELECT treaty_no, hull_ref, sum_insured, settlement_date, peril_code, port_of_loading "
        "FROM qnm.hull_treaty WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_treaty_open_2: %d rows', len(frame))
    return frame


