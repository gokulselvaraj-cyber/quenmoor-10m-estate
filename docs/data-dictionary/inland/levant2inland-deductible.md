# Levant2Inland Deductible

The nightly batch picks up open levant2inland deductible records and carries them into the bordereau extract.
Finance reconciles the levant2inland deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| inland ref | str | 10 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| created by | str | 12 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| quantity | int | 9 |

Owner: Claims team.
