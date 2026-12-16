# Emea1Cargo Hold

Every change to a emea1cargo hold is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1cargo hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 12 |
| broker ref | str | 14 |
| status code | code | 3 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |

Owner: Claims team.
