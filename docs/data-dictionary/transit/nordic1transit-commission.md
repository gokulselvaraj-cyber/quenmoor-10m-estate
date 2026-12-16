# Nordic1Transit Commission

The nightly batch picks up open nordic1transit commission records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1transit commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 12 |
| quantity | int | 9 |
| created ts | ts | 26 |
| peril code | code | 4 |
| cargo class | code | 4 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| container count | int | 5 |

Owner: Claims team.
