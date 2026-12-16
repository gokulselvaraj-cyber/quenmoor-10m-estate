# Nordic1Inland Insured

Finance reconciles the nordic1inland insured totals against the ledger at the end of each period.
The nightly batch picks up open nordic1inland insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 10 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| line count | int | 5 |
| created by | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
