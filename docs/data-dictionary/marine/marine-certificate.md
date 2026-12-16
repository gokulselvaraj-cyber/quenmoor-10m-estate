# Marine Certificate

Finance reconciles the marine certificate totals against the ledger at the end of each period.
The marine certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| settlement date | date | 8 |

Owner: Claims team.
