# Apac Broker Voyage

The apac broker voyage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac broker voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 16 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| line count | int | 5 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Finance team.
