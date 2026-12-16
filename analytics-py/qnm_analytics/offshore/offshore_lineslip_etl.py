"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_lineslip_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the offshore lineslip rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge "
        "FROM qnm.offshore_lineslip WHERE treaty_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_offshore_lineslip_delta: %d rows', len(frame))
    return frame


def load_offshore_lineslip_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the offshore lineslip rows for one rate pct and tidy the column types."""
    query = (
        "SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge "
        "FROM qnm.offshore_lineslip WHERE rate_pct = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_offshore_lineslip_period: %d rows', len(frame))
    return frame


def load_offshore_lineslip_daily(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore lineslip rows for one peril code and tidy the column types."""
    query = (
        "SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge "
        "FROM qnm.offshore_lineslip WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_offshore_lineslip_daily: %d rows', len(frame))
    return frame


def is_offshore_lineslip_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore lineslip extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_lineslip_period_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the offshore lineslip rows for one rate pct and tidy the column types."""
    query = (
        "SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge "
        "FROM qnm.offshore_lineslip WHERE rate_pct = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_offshore_lineslip_period_2: %d rows', len(frame))
    return frame


def load_offshore_lineslip_period_3(conn, lineslip_no: str) -> pd.DataFrame:
    """Read the offshore lineslip rows for one lineslip no and tidy the column types."""
    query = (
        "SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge "
        "FROM qnm.offshore_lineslip WHERE lineslip_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(lineslip_no,))
    log.info('load_offshore_lineslip_period_3: %d rows', len(frame))
    return frame


def is_offshore_lineslip_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore lineslip validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_lineslip_open(conn, lineslip_no: str) -> pd.DataFrame:
    """Read the offshore lineslip rows for one lineslip no and tidy the column types."""
    query = (
        "SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge "
        "FROM qnm.offshore_lineslip WHERE lineslip_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(lineslip_no,))
    log.info('load_offshore_lineslip_open: %d rows', len(frame))
    return frame


def load_offshore_lineslip_daily_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the offshore lineslip rows for one net amount and tidy the column types."""
    query = (
        "SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge "
        "FROM qnm.offshore_lineslip WHERE net_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_offshore_lineslip_daily_2: %d rows', len(frame))
    return frame


def load_offshore_lineslip_open_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the offshore lineslip rows for one tax amount and tidy the column types."""
    query = (
        "SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge "
        "FROM qnm.offshore_lineslip WHERE tax_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_offshore_lineslip_open_2: %d rows', len(frame))
    return frame


def load_offshore_lineslip_open_3(conn, remarks: str) -> pd.DataFrame:
    """Read the offshore lineslip rows for one remarks and tidy the column types."""
    query = (
        "SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge "
        "FROM qnm.offshore_lineslip WHERE remarks = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_offshore_lineslip_open_3: %d rows', len(frame))
    return frame


def is_offshore_lineslip_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore lineslip approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_lineslip_open_4(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the offshore lineslip rows for one tax amount and tidy the column types."""
    query = (
        "SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge "
        "FROM qnm.offshore_lineslip WHERE tax_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_offshore_lineslip_open_4: %d rows', len(frame))
    return frame


def is_offshore_lineslip_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore lineslip recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_lineslip_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore lineslip extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


