# Gulf Transit Audit

The gulf transit audit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf transit audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 16 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| peril code | code | 4 |
| currency code | code | 3 |
| quantity | int | 9 |
| deductible amount | dec | 15 |

Owner: Claims team.
