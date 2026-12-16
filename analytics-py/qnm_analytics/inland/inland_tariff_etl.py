"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_tariff_period(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland tariff rows for one lien flag and tidy the column types."""
    query = (
        "SELECT tariff_no, inland_ref, treaty_ref, port_of_loading, effective_date, insured_name "
        "FROM qnm.inland_tariff WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_tariff_period: %d rows', len(frame))
    return frame


def is_inland_tariff_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland tariff validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_tariff_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the inland tariff rows for one contact email and tidy the column types."""
    query = (
        "SELECT tariff_no, inland_ref, treaty_ref, port_of_loading, effective_date, insured_name "
        "FROM qnm.inland_tariff WHERE contact_email = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_tariff_daily: %d rows', len(frame))
    return frame


def is_inland_tariff_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland tariff extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_tariff_period_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland tariff rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT tariff_no, inland_ref, treaty_ref, port_of_loading, effective_date, insured_name "
        "FROM qnm.inland_tariff WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_tariff_period_2: %d rows', len(frame))
    return frame


def load_inland_tariff_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the inland tariff rows for one effective date and tidy the column types."""
    query = (
        "SELECT tariff_no, inland_ref, treaty_ref, port_of_loading, effective_date, insured_name "
        "FROM qnm.inland_tariff WHERE effective_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_tariff_open: %d rows', len(frame))
    return frame


