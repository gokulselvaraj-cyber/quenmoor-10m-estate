# Amer Hull Claim

Every change to a amer hull claim is written to the audit table with the user id and a timestamp.
Every change to a amer hull claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| hull ref | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| created by | str | 12 |
| port of discharge | str | 5 |
| priority | int | 3 |

Owner: Underwriting team.
