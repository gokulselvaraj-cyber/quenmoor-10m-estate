# Baltic Marine Payment

Finance reconciles the baltic marine payment totals against the ledger at the end of each period.
The nightly batch picks up open baltic marine payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 16 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| peril code | code | 4 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
