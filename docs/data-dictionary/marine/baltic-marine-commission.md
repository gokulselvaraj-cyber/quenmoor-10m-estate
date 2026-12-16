# Baltic Marine Commission

The nightly batch picks up open baltic marine commission records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic marine commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| marine ref | str | 12 |
| vessel name | str | 40 |
| line count | int | 5 |
| net amount | dec | 15 |
| quantity | int | 9 |
| priority | int | 3 |
| currency code | code | 3 |
| country code | code | 2 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |

Owner: Claims team.
