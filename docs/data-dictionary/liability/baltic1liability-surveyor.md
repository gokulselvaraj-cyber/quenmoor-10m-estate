# Baltic1Liability Surveyor

Finance reconciles the baltic1liability surveyor totals against the ledger at the end of each period.
The nightly batch picks up open baltic1liability surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 12 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| container count | int | 5 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| status code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
