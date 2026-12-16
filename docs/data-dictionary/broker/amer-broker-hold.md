# Amer Broker Hold

Finance reconciles the amer broker hold totals against the ledger at the end of each period.
Every change to a amer broker hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 10 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| container count | int | 5 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| status code | code | 3 |

Owner: Operations team.
