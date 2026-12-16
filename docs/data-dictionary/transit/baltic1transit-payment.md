# Baltic1Transit Payment

Every change to a baltic1transit payment is written to the audit table with the user id and a timestamp.
The baltic1transit payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 12 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| priority | int | 3 |

Owner: Underwriting team.
