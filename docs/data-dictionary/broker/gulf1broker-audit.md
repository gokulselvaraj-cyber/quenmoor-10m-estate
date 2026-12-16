# Gulf1Broker Audit

Every change to a gulf1broker audit is written to the audit table with the user id and a timestamp.
Every change to a gulf1broker audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 10 |
| port of discharge | str | 5 |
| status code | code | 3 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |

Owner: Operations team.
