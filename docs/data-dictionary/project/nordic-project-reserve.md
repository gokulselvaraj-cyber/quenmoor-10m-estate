# Nordic Project Reserve

Underwriting authority limits apply to the nordic project reserve; amounts above the limit go to a referral queue.
Every change to a nordic project reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| country code | code | 2 |
| created ts | ts | 26 |
| container count | int | 5 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| status code | code | 3 |
| line count | int | 5 |

Owner: Operations team.
