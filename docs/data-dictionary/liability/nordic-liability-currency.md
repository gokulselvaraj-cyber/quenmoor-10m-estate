# Nordic Liability Currency

Every change to a nordic liability currency is written to the audit table with the user id and a timestamp.
The nordic liability currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| liability ref | str | 16 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| status code | code | 3 |
| country code | code | 2 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| contact email | str | 80 |
| priority | int | 3 |
| deductible amount | dec | 15 |

Owner: Operations team.
