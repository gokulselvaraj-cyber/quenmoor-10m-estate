# Levant2Broker Inspection

Underwriting authority limits apply to the levant2broker inspection; amounts above the limit go to a referral queue.
Every change to a levant2broker inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 10 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| contact email | str | 80 |
| created by | str | 12 |

Owner: Claims team.
