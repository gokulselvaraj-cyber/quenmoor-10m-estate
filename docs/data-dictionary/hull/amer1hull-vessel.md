# Amer1Hull Vessel

Finance reconciles the amer1hull vessel totals against the ledger at the end of each period.
Every change to a amer1hull vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 10 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| container count | int | 5 |

Owner: Underwriting team.
