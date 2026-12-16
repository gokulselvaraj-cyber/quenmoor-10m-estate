"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_tariff_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the liability tariff rows for one broker ref and tidy the column types."""
    query = (
        "SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref "
        "FROM qnm.liability_tariff WHERE broker_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_liability_tariff_open: %d rows', len(frame))
    return frame


def is_liability_tariff_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability tariff allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_tariff_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability tariff posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_tariff_delta(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the liability tariff rows for one lien flag and tidy the column types."""
    query = (
        "SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref "
        "FROM qnm.liability_tariff WHERE lien_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_liability_tariff_delta: %d rows', len(frame))
    return frame


def load_liability_tariff_daily(conn, container_count: int) -> pd.DataFrame:
    """Read the liability tariff rows for one container count and tidy the column types."""
    query = (
        "SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref "
        "FROM qnm.liability_tariff WHERE container_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_liability_tariff_daily: %d rows', len(frame))
    return frame


def load_liability_tariff_open_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the liability tariff rows for one lien flag and tidy the column types."""
    query = (
        "SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref "
        "FROM qnm.liability_tariff WHERE lien_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_liability_tariff_open_2: %d rows', len(frame))
    return frame


def is_liability_tariff_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability tariff re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_tariff_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability tariff extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_tariff_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the liability tariff rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref "
        "FROM qnm.liability_tariff WHERE port_of_discharge = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_liability_tariff_period: %d rows', len(frame))
    return frame


def load_liability_tariff_daily_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the liability tariff rows for one currency code and tidy the column types."""
    query = (
        "SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref "
        "FROM qnm.liability_tariff WHERE currency_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_liability_tariff_daily_2: %d rows', len(frame))
    return frame


def load_liability_tariff_daily_3(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability tariff rows for one liability ref and tidy the column types."""
    query = (
        "SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref "
        "FROM qnm.liability_tariff WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    log.info('load_liability_tariff_daily_3: %d rows', len(frame))
    return frame


def load_liability_tariff_open_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the liability tariff rows for one broker ref and tidy the column types."""
    query = (
        "SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref "
        "FROM qnm.liability_tariff WHERE broker_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_liability_tariff_open_3: %d rows', len(frame))
    return frame


def load_liability_tariff_period_2(conn, tariff_no: str) -> pd.DataFrame:
    """Read the liability tariff rows for one tariff no and tidy the column types."""
    query = (
        "SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref "
        "FROM qnm.liability_tariff WHERE tariff_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(tariff_no,))
    log.info('load_liability_tariff_period_2: %d rows', len(frame))
    return frame


def load_liability_tariff_daily_4(conn, tariff_no: str) -> pd.DataFrame:
    """Read the liability tariff rows for one tariff no and tidy the column types."""
    query = (
        "SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref "
        "FROM qnm.liability_tariff WHERE tariff_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(tariff_no,))
    log.info('load_liability_tariff_daily_4: %d rows', len(frame))
    return frame


def load_liability_tariff_delta_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the liability tariff rows for one lien flag and tidy the column types."""
    query = (
        "SELECT tariff_no, liability_ref, lien_flag, port_of_discharge, container_count, broker_ref "
        "FROM qnm.liability_tariff WHERE lien_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_liability_tariff_delta_2: %d rows', len(frame))
    return frame


def is_liability_tariff_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability tariff recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


