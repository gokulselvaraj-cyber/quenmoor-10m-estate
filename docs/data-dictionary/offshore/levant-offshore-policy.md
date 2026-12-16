# Levant Offshore Policy

Finance reconciles the levant offshore policy totals against the ledger at the end of each period.
Every change to a levant offshore policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 12 |
| container count | int | 5 |
| priority | int | 3 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
