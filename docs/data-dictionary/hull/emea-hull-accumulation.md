# Emea Hull Accumulation

Every change to a emea hull accumulation is written to the audit table with the user id and a timestamp.
Finance reconciles the emea hull accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 10 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| created by | str | 12 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| country code | code | 2 |
| port of loading | str | 5 |
| port of discharge | str | 5 |

Owner: Operations team.
