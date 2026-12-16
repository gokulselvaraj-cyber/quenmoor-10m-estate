# Emea1Transit Route

Finance reconciles the emea1transit route totals against the ledger at the end of each period.
The emea1transit route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| cargo class | code | 4 |
| sum insured | dec | 15 |

Owner: Finance team.
