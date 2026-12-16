# Iberia Transit Referral

The nightly batch picks up open iberia transit referral records and carries them into the bordereau extract.
Every change to a iberia transit referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 10 |
| cargo class | code | 4 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| expiry date | date | 8 |

Owner: Claims team.
