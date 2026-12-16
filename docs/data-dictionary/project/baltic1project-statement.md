# Baltic1Project Statement

Underwriting authority limits apply to the baltic1project statement; amounts above the limit go to a referral queue.
Every change to a baltic1project statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| project ref | str | 12 |
| cargo class | code | 4 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| status code | code | 3 |

Owner: Reinsurance team.
