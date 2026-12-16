"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_shipment_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull shipment reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_shipment_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull shipment reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_shipment_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull shipment rows for one sum insured and tidy the column types."""
    query = (
        "SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured "
        "FROM qnm.hull_shipment WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_shipment_daily: %d rows', len(frame))
    return frame


def load_hull_shipment_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the hull shipment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured "
        "FROM qnm.hull_shipment WHERE cargo_class = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_shipment_open: %d rows', len(frame))
    return frame


def load_hull_shipment_delta(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull shipment rows for one hull ref and tidy the column types."""
    query = (
        "SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured "
        "FROM qnm.hull_shipment WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_shipment_delta: %d rows', len(frame))
    return frame


def load_hull_shipment_delta_2(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull shipment rows for one hull ref and tidy the column types."""
    query = (
        "SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured "
        "FROM qnm.hull_shipment WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_shipment_delta_2: %d rows', len(frame))
    return frame


def is_hull_shipment_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull shipment reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_shipment_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull shipment reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_shipment_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull shipment approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_shipment_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull shipment approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_shipment_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull shipment flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_shipment_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull shipment allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_shipment_open_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the hull shipment rows for one currency code and tidy the column types."""
    query = (
        "SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured "
        "FROM qnm.hull_shipment WHERE currency_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_shipment_open_2: %d rows', len(frame))
    return frame


def load_hull_shipment_delta_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull shipment rows for one expiry date and tidy the column types."""
    query = (
        "SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured "
        "FROM qnm.hull_shipment WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_shipment_delta_3: %d rows', len(frame))
    return frame


def load_hull_shipment_open_3(conn, created_by: str) -> pd.DataFrame:
    """Read the hull shipment rows for one created by and tidy the column types."""
    query = (
        "SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured "
        "FROM qnm.hull_shipment WHERE created_by = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_shipment_open_3: %d rows', len(frame))
    return frame


def load_hull_shipment_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the hull shipment rows for one effective date and tidy the column types."""
    query = (
        "SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured "
        "FROM qnm.hull_shipment WHERE effective_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_shipment_period: %d rows', len(frame))
    return frame


