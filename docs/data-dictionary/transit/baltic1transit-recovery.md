# Baltic1Transit Recovery

Every change to a baltic1transit recovery is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1transit recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 12 |
| currency code | code | 3 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| status code | code | 3 |
| quantity | int | 9 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |

Owner: Underwriting team.
