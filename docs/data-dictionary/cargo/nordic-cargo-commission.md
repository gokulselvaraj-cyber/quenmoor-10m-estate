# Nordic Cargo Commission

Every change to a nordic cargo commission is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic cargo commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 16 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| currency code | code | 3 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
