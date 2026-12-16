# Iberia Transit Excess

Finance reconciles the iberia transit excess totals against the ledger at the end of each period.
The iberia transit excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| effective date | date | 8 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| remarks | str | 120 |
| status code | code | 3 |
| voyage ref | str | 16 |

Owner: Finance team.
