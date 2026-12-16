# Emea Cargo Accumulation

Every change to a emea cargo accumulation is written to the audit table with the user id and a timestamp.
Finance reconciles the emea cargo accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 10 |
| lien flag | bool | 1 |
| priority | int | 3 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |

Owner: Underwriting team.
