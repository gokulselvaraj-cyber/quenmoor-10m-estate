# Gulf Liability Commission

Underwriting authority limits apply to the gulf liability commission; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf liability commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 16 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| insured name | str | 60 |
| country code | code | 2 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Claims team.
