"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_shipment_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage shipment loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_shipment_delta(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the storage shipment rows for one sum insured and tidy the column types."""
    query = (
        "SELECT shipment_no, storage_ref, sum_insured, updated_ts, reserve_amount, tax_amount "
        "FROM qnm.storage_shipment WHERE sum_insured = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_shipment_delta: %d rows', len(frame))
    return frame


def load_storage_shipment_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the storage shipment rows for one port of loading and tidy the column types."""
    query = (
        "SELECT shipment_no, storage_ref, sum_insured, updated_ts, reserve_amount, tax_amount "
        "FROM qnm.storage_shipment WHERE port_of_loading = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_shipment_period: %d rows', len(frame))
    return frame


def load_storage_shipment_open(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the storage shipment rows for one sum insured and tidy the column types."""
    query = (
        "SELECT shipment_no, storage_ref, sum_insured, updated_ts, reserve_amount, tax_amount "
        "FROM qnm.storage_shipment WHERE sum_insured = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_shipment_open: %d rows', len(frame))
    return frame


