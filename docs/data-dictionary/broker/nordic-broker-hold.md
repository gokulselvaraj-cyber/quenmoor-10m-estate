# Nordic Broker Hold

Every change to a nordic broker hold is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic broker hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| priority | int | 3 |
| currency code | code | 3 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Operations team.
