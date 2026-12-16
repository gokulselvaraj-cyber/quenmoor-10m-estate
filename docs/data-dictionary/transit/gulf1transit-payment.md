# Gulf1Transit Payment

Finance reconciles the gulf1transit payment totals against the ledger at the end of each period.
The nightly batch picks up open gulf1transit payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 16 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| created by | str | 12 |
| remarks | str | 120 |

Owner: Claims team.
