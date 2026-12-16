# Iberia1Liability Cession

The nightly batch picks up open iberia1liability cession records and carries them into the bordereau extract.
The iberia1liability cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 12 |
| peril code | code | 4 |
| line count | int | 5 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| country code | code | 2 |

Owner: Finance team.
