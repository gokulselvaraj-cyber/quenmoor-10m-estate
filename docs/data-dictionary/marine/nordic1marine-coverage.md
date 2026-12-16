# Nordic1Marine Coverage

Underwriting authority limits apply to the nordic1marine coverage; amounts above the limit go to a referral queue.
Every change to a nordic1marine coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| country code | code | 2 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| created by | str | 12 |
| updated ts | ts | 26 |

Owner: Underwriting team.
