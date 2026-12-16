# Baltic1Fleet Binder

Underwriting authority limits apply to the baltic1fleet binder; amounts above the limit go to a referral queue.
Every change to a baltic1fleet binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 12 |
| remarks | str | 120 |
| quantity | int | 9 |
| status code | code | 3 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |

Owner: Finance team.
