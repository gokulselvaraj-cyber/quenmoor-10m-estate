# Emea1Offshore Reconciliation

The emea1offshore reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1offshore reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 12 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| created by | str | 12 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |

Owner: Reinsurance team.
