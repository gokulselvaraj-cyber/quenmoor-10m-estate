# Gulf Hull Accumulation

Every change to a gulf hull accumulation is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf hull accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 16 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| currency code | code | 3 |
| priority | int | 3 |
| country code | code | 2 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Operations team.
