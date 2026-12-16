# Emea Transit Binder

Every change to a emea transit binder is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea transit binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 16 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| insured name | str | 60 |
| cargo class | code | 4 |
| created by | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| currency code | code | 3 |
| updated ts | ts | 26 |

Owner: Operations team.
