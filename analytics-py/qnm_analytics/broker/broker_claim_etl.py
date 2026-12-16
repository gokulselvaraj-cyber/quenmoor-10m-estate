"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_claim_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the broker claim rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT claim_no, broker_ref, status_code, sum_insured, gross_amount, voyage_ref "
        "FROM qnm.broker_claim WHERE deductible_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_claim_open: %d rows', len(frame))
    return frame


def load_broker_claim_open_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the broker claim rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT claim_no, broker_ref, status_code, sum_insured, gross_amount, voyage_ref "
        "FROM qnm.broker_claim WHERE deductible_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_claim_open_2: %d rows', len(frame))
    return frame


def load_broker_claim_open_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the broker claim rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT claim_no, broker_ref, status_code, sum_insured, gross_amount, voyage_ref "
        "FROM qnm.broker_claim WHERE voyage_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_claim_open_3: %d rows', len(frame))
    return frame


def load_broker_claim_daily(conn, peril_code: str) -> pd.DataFrame:
    """Read the broker claim rows for one peril code and tidy the column types."""
    query = (
        "SELECT claim_no, broker_ref, status_code, sum_insured, gross_amount, voyage_ref "
        "FROM qnm.broker_claim WHERE peril_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_claim_daily: %d rows', len(frame))
    return frame


