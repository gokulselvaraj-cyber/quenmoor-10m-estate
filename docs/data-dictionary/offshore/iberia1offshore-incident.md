# Iberia1Offshore Incident

Finance reconciles the iberia1offshore incident totals against the ledger at the end of each period.
Every change to a iberia1offshore incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 16 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| port of loading | str | 5 |
| status code | code | 3 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| gross amount | dec | 15 |

Owner: Underwriting team.
