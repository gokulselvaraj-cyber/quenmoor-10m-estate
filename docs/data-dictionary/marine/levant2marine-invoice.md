# Levant2Marine Invoice

Every change to a levant2marine invoice is written to the audit table with the user id and a timestamp.
Every change to a levant2marine invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 10 |
| gross amount | dec | 15 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| expiry date | date | 8 |

Owner: Operations team.
