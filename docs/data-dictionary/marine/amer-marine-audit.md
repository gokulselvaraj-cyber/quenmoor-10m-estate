# Amer Marine Audit

The amer marine audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer marine audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 12 |
| quantity | int | 9 |
| created ts | ts | 26 |
| priority | int | 3 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| currency code | code | 3 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| created by | str | 12 |
| cargo class | code | 4 |
| status code | code | 3 |

Owner: Operations team.
