# Amer Liability Currency

The amer liability currency is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer liability currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| liability ref | str | 10 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| effective date | date | 8 |
| currency code | code | 3 |
| contact email | str | 80 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Underwriting team.
