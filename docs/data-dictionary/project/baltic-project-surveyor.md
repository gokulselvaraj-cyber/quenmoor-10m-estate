# Baltic Project Surveyor

Finance reconciles the baltic project surveyor totals against the ledger at the end of each period.
The baltic project surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| vessel name | str | 40 |

Owner: Underwriting team.
