# Storage Treaty

Finance reconciles the storage treaty totals against the ledger at the end of each period.
Every change to a storage treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 12 |
| insured name | str | 60 |
| priority | int | 3 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| vessel name | str | 40 |

Owner: Underwriting team.
