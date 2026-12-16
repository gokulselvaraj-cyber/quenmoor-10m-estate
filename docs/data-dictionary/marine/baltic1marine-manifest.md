# Baltic1Marine Manifest

Finance reconciles the baltic1marine manifest totals against the ledger at the end of each period.
The baltic1marine manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 16 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| created by | str | 12 |

Owner: Finance team.
