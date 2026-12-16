# Gulf Cargo Peril

Finance reconciles the gulf cargo peril totals against the ledger at the end of each period.
The gulf cargo peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 16 |
| net amount | dec | 15 |
| line count | int | 5 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |

Owner: Claims team.
