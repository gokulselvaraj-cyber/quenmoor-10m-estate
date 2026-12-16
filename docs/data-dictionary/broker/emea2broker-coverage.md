# Emea2Broker Coverage

Every change to a emea2broker coverage is written to the audit table with the user id and a timestamp.
The emea2broker coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 10 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| expiry date | date | 8 |
| peril code | code | 4 |

Owner: Finance team.
