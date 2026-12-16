"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_currency_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the project currency rows for one sum insured and tidy the column types."""
    query = (
        "SELECT currency_no, project_ref, cargo_class, port_of_discharge, quantity, line_count "
        "FROM qnm.project_currency WHERE sum_insured = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    log.info('load_project_currency_period: %d rows', len(frame))
    return frame


def load_project_currency_period_2(conn, currency_no: str) -> pd.DataFrame:
    """Read the project currency rows for one currency no and tidy the column types."""
    query = (
        "SELECT currency_no, project_ref, cargo_class, port_of_discharge, quantity, line_count "
        "FROM qnm.project_currency WHERE currency_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_no,))
    log.info('load_project_currency_period_2: %d rows', len(frame))
    return frame


def load_project_currency_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the project currency rows for one country code and tidy the column types."""
    query = (
        "SELECT currency_no, project_ref, cargo_class, port_of_discharge, quantity, line_count "
        "FROM qnm.project_currency WHERE country_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_project_currency_delta: %d rows', len(frame))
    return frame


def load_project_currency_delta_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the project currency rows for one vessel name and tidy the column types."""
    query = (
        "SELECT currency_no, project_ref, cargo_class, port_of_discharge, quantity, line_count "
        "FROM qnm.project_currency WHERE vessel_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_project_currency_delta_2: %d rows', len(frame))
    return frame


