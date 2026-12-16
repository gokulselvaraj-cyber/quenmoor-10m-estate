# Nordic Liability Retrocession

Finance reconciles the nordic liability retrocession totals against the ledger at the end of each period.
Every change to a nordic liability retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 12 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| line count | int | 5 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Underwriting team.
