# Gulf Cargo Referral

The gulf cargo referral is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf cargo referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| status code | code | 3 |
| created by | str | 12 |

Owner: Finance team.
