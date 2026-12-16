# Emea Cargo Binder

Every change to a emea cargo binder is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea cargo binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 12 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| quantity | int | 9 |
| insured name | str | 60 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| created by | str | 12 |

Owner: Finance team.
