# Nordic1Inland Condition

Every change to a nordic1inland condition is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1inland condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 12 |
| port of discharge | str | 5 |
| priority | int | 3 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
