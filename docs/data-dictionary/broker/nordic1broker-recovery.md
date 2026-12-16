# Nordic1Broker Recovery

Every change to a nordic1broker recovery is written to the audit table with the user id and a timestamp.
Every change to a nordic1broker recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| contact email | str | 80 |

Owner: Operations team.
