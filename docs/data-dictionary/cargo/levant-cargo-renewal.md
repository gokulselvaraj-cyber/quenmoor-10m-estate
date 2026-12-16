# Levant Cargo Renewal

Finance reconciles the levant cargo renewal totals against the ledger at the end of each period.
Every change to a levant cargo renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| created by | str | 12 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
