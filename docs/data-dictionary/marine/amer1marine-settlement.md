# Amer1Marine Settlement

The amer1marine settlement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1marine settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| marine ref | str | 12 |
| cargo class | code | 4 |
| line count | int | 5 |
| country code | code | 2 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| container count | int | 5 |

Owner: Claims team.
