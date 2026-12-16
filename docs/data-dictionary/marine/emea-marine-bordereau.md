# Emea Marine Bordereau

Finance reconciles the emea marine bordereau totals against the ledger at the end of each period.
Every change to a emea marine bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 16 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| currency code | code | 3 |

Owner: Underwriting team.
