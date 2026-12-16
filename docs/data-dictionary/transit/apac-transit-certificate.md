# Apac Transit Certificate

The apac transit certificate is created when the broker binds cover and is closed once the final settlement is posted.
The apac transit certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 12 |
| approved flag | bool | 1 |
| status code | code | 3 |
| quantity | int | 9 |
| created ts | ts | 26 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| remarks | str | 120 |
| priority | int | 3 |

Owner: Operations team.
