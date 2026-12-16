# Baltic Transit Statement

Finance reconciles the baltic transit statement totals against the ledger at the end of each period.
The nightly batch picks up open baltic transit statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |

Owner: Reinsurance team.
