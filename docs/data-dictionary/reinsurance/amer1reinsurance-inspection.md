# Amer1Reinsurance Inspection

The nightly batch picks up open amer1reinsurance inspection records and carries them into the bordereau extract.
The amer1reinsurance inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 10 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| port of loading | str | 5 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| remarks | str | 120 |
| insured name | str | 60 |
| line count | int | 5 |
| settlement date | date | 8 |

Owner: Finance team.
