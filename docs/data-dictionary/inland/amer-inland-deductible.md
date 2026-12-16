# Amer Inland Deductible

The amer inland deductible is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer inland deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| inland ref | str | 10 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| broker ref | str | 14 |

Owner: Finance team.
