"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_certificate_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage certificate validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_certificate_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the storage certificate rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT certificate_no, storage_ref, contact_email, sum_insured, cancelled_flag, port_of_discharge "
        "FROM qnm.storage_certificate WHERE port_of_discharge = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_certificate_open: %d rows', len(frame))
    return frame


def load_storage_certificate_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the storage certificate rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT certificate_no, storage_ref, contact_email, sum_insured, cancelled_flag, port_of_discharge "
        "FROM qnm.storage_certificate WHERE port_of_discharge = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_certificate_period: %d rows', len(frame))
    return frame


def load_storage_certificate_delta(conn, certificate_no: str) -> pd.DataFrame:
    """Read the storage certificate rows for one certificate no and tidy the column types."""
    query = (
        "SELECT certificate_no, storage_ref, contact_email, sum_insured, cancelled_flag, port_of_discharge "
        "FROM qnm.storage_certificate WHERE certificate_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(certificate_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_certificate_delta: %d rows', len(frame))
    return frame


def is_storage_certificate_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage certificate posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


