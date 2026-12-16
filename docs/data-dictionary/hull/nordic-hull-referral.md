# Nordic Hull Referral

Every change to a nordic hull referral is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic hull referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 12 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| container count | int | 5 |
| priority | int | 3 |

Owner: Finance team.
