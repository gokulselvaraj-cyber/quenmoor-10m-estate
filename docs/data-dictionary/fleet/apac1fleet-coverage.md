# Apac1Fleet Coverage

The apac1fleet coverage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1fleet coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 12 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Finance team.
