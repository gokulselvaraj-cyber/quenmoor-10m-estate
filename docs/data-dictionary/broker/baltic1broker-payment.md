# Baltic1Broker Payment

The baltic1broker payment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1broker payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 16 |
| created by | str | 12 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| insured name | str | 60 |

Owner: Underwriting team.
