# Hull Certificate

Every change to a hull certificate is written to the audit table with the user id and a timestamp.
Every change to a hull certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| line count | int | 5 |
| currency code | code | 3 |

Owner: Reinsurance team.
