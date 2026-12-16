"""variance_api - for the claims handler queue."""

import os

import pandas as pd
import psycopg2
from fastapi import FastAPI, Query


app = FastAPI(title='Quenmoor settlement analytics')


@app.post("/v1/reports/settlement-variance")
def settlement_variance(period: str = Query(..., pattern=r'^\d{4}-\d{2}$')) -> dict:
    """Compare the booked ledger against the settlement extract for one period."""
    conn = psycopg2.connect(os.environ['QNM_ANALYTICS_DSN'])
    try:
        frame = pd.read_sql(
            "SELECT SETTLEMENT_REF, LEDGER_AMOUNT, EXTRACT_AMOUNT FROM QNM.SETTLEMENT_LEDGER WHERE PERIOD = %s",
            conn,
            params=(period,),
        )
    finally:
        conn.close()
    frame['variance'] = frame['LEDGER_AMOUNT'] - frame['EXTRACT_AMOUNT']
    breaks = frame[frame['variance'].abs() > 0.005]
    return {'period': period, 'rows': int(len(frame)), 'breaks': int(len(breaks)),
            'net_variance': float(frame['variance'].sum())}

