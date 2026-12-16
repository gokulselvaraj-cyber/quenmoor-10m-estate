# Gulf Inland Premium

Finance reconciles the gulf inland premium totals against the ledger at the end of each period.
The gulf inland premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| net amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| voyage ref | str | 16 |

Owner: Underwriting team.
