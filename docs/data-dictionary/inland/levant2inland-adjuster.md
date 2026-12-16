# Levant2Inland Adjuster

Finance reconciles the levant2inland adjuster totals against the ledger at the end of each period.
The nightly batch picks up open levant2inland adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| expiry date | date | 8 |

Owner: Operations team.
