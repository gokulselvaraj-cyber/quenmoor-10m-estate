# Emea1Fleet Port

The emea1fleet port is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1fleet port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 10 |
| currency code | code | 3 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| priority | int | 3 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Reinsurance team.
