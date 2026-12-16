# Apac Broker Accumulation

The apac broker accumulation is created when the broker binds cover and is closed once the final settlement is posted.
The apac broker accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.
