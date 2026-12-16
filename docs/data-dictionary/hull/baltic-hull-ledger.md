# Baltic Hull Ledger

The baltic hull ledger is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic hull ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 10 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| remarks | str | 120 |
| status code | code | 3 |
| settlement date | date | 8 |
| container count | int | 5 |
| created by | str | 12 |

Owner: Operations team.
