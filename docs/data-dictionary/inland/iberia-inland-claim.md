# Iberia Inland Claim

The nightly batch picks up open iberia inland claim records and carries them into the bordereau extract.
Finance reconciles the iberia inland claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 10 |
| status code | code | 3 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| created ts | ts | 26 |

Owner: Operations team.
