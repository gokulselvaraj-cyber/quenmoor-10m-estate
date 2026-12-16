# Gulf1Liability Certificate

Finance reconciles the gulf1liability certificate totals against the ledger at the end of each period.
The gulf1liability certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| updated ts | ts | 26 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Underwriting team.
