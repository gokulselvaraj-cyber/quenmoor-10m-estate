# Nordic1Broker Retrocession

The nordic1broker retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1broker retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 16 |
| contact email | str | 80 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| peril code | code | 4 |
| approved flag | bool | 1 |

Owner: Finance team.
