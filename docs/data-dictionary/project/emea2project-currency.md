# Emea2Project Currency

Finance reconciles the emea2project currency totals against the ledger at the end of each period.
The emea2project currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 12 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| effective date | date | 8 |
| tax amount | dec | 13 |

Owner: Operations team.
