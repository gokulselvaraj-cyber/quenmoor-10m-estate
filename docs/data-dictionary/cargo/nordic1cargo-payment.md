# Nordic1Cargo Payment

Finance reconciles the nordic1cargo payment totals against the ledger at the end of each period.
The nightly batch picks up open nordic1cargo payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 10 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| priority | int | 3 |
| quantity | int | 9 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| expiry date | date | 8 |

Owner: Claims team.
