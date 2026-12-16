# Emea2Project Vessel

Finance reconciles the emea2project vessel totals against the ledger at the end of each period.
The emea2project vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 16 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| created ts | ts | 26 |

Owner: Claims team.
