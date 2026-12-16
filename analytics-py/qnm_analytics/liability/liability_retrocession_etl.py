"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_retrocession_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the liability retrocession rows for one insured name and tidy the column types."""
    query = (
        "SELECT retrocession_no, liability_ref, container_count, sum_insured, insured_name, gross_amount "
        "FROM qnm.liability_retrocession WHERE insured_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_retrocession_open: %d rows', len(frame))
    return frame


def load_liability_retrocession_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the liability retrocession rows for one net amount and tidy the column types."""
    query = (
        "SELECT retrocession_no, liability_ref, container_count, sum_insured, insured_name, gross_amount "
        "FROM qnm.liability_retrocession WHERE net_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_retrocession_daily: %d rows', len(frame))
    return frame


def load_liability_retrocession_open_2(conn, created_by: str) -> pd.DataFrame:
    """Read the liability retrocession rows for one created by and tidy the column types."""
    query = (
        "SELECT retrocession_no, liability_ref, container_count, sum_insured, insured_name, gross_amount "
        "FROM qnm.liability_retrocession WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_retrocession_open_2: %d rows', len(frame))
    return frame


