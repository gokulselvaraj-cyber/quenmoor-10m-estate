# Gulf1Liability Exclusion

Finance reconciles the gulf1liability exclusion totals against the ledger at the end of each period.
The gulf1liability exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| container count | int | 5 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Underwriting team.
