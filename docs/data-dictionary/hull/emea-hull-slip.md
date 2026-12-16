# Emea Hull Slip

Finance reconciles the emea hull slip totals against the ledger at the end of each period.
Every change to a emea hull slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 16 |
| broker ref | str | 14 |
| insured name | str | 60 |
| peril code | code | 4 |
| port of loading | str | 5 |
| container count | int | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Operations team.
