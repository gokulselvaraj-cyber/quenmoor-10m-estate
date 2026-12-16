# Amer Project Payment

Finance reconciles the amer project payment totals against the ledger at the end of each period.
Every change to a amer project payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 10 |
| quantity | int | 9 |
| status code | code | 3 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
