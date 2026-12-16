# Gulf Hull Commission

Every change to a gulf hull commission is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf hull commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| port of discharge | str | 5 |
| created by | str | 12 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| line count | int | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| expiry date | date | 8 |

Owner: Operations team.
