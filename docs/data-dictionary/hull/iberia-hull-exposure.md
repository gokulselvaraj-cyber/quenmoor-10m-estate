# Iberia Hull Exposure

Every change to a iberia hull exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia hull exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 10 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| status code | code | 3 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| created by | str | 12 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |

Owner: Operations team.
