# Gulf Storage Retrocession

The gulf storage retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf storage retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 16 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| contact email | str | 80 |

Owner: Claims team.
