# Nordic1Marine Commission

Every change to a nordic1marine commission is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1marine commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| marine ref | str | 12 |
| priority | int | 3 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Finance team.
