"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_exposure_period(conn, quantity: int) -> pd.DataFrame:
    """Read the marine exposure rows for one quantity and tidy the column types."""
    query = (
        "SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code "
        "FROM qnm.marine_exposure WHERE quantity = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_marine_exposure_period: %d rows', len(frame))
    return frame


def load_marine_exposure_daily(conn, container_count: int) -> pd.DataFrame:
    """Read the marine exposure rows for one container count and tidy the column types."""
    query = (
        "SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code "
        "FROM qnm.marine_exposure WHERE container_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_marine_exposure_daily: %d rows', len(frame))
    return frame


def load_marine_exposure_open(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the marine exposure rows for one net amount and tidy the column types."""
    query = (
        "SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code "
        "FROM qnm.marine_exposure WHERE net_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_marine_exposure_open: %d rows', len(frame))
    return frame


def is_marine_exposure_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine exposure approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_exposure_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine exposure enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_exposure_open_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the marine exposure rows for one net amount and tidy the column types."""
    query = (
        "SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code "
        "FROM qnm.marine_exposure WHERE net_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_marine_exposure_open_2: %d rows', len(frame))
    return frame


def load_marine_exposure_open_3(conn, quantity: int) -> pd.DataFrame:
    """Read the marine exposure rows for one quantity and tidy the column types."""
    query = (
        "SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code "
        "FROM qnm.marine_exposure WHERE quantity = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_marine_exposure_open_3: %d rows', len(frame))
    return frame


def load_marine_exposure_open_4(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the marine exposure rows for one lien flag and tidy the column types."""
    query = (
        "SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code "
        "FROM qnm.marine_exposure WHERE lien_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_marine_exposure_open_4: %d rows', len(frame))
    return frame


def is_marine_exposure_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine exposure allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_exposure_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine exposure reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_exposure_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine exposure screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_exposure_open_5(conn, container_count: int) -> pd.DataFrame:
    """Read the marine exposure rows for one container count and tidy the column types."""
    query = (
        "SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code "
        "FROM qnm.marine_exposure WHERE container_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_marine_exposure_open_5: %d rows', len(frame))
    return frame


def load_marine_exposure_period_2(conn, quantity: int) -> pd.DataFrame:
    """Read the marine exposure rows for one quantity and tidy the column types."""
    query = (
        "SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code "
        "FROM qnm.marine_exposure WHERE quantity = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_marine_exposure_period_2: %d rows', len(frame))
    return frame


def load_marine_exposure_daily_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the marine exposure rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code "
        "FROM qnm.marine_exposure WHERE surveyor_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_marine_exposure_daily_2: %d rows', len(frame))
    return frame


def is_marine_exposure_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine exposure re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_exposure_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the marine exposure rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code "
        "FROM qnm.marine_exposure WHERE surveyor_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_marine_exposure_delta: %d rows', len(frame))
    return frame


