# Levant Liability Depot

Underwriting authority limits apply to the levant liability depot; amounts above the limit go to a referral queue.
Every change to a levant liability depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 16 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |

Owner: Operations team.
