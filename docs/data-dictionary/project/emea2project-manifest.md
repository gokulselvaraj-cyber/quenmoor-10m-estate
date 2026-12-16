# Emea2Project Manifest

The emea2project manifest is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2project manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 12 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| quantity | int | 9 |
| currency code | code | 3 |
| contact email | str | 80 |

Owner: Finance team.
