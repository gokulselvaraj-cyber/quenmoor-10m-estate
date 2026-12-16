# Levant Offshore Reserve

Every change to a levant offshore reserve is written to the audit table with the user id and a timestamp.
Finance reconciles the levant offshore reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 16 |
| rate pct | dec | 7 |
| status code | code | 3 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| country code | code | 2 |
| net amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Operations team.
