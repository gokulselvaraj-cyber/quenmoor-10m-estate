# Apac1Liability Settlement

Every change to a apac1liability settlement is written to the audit table with the user id and a timestamp.
Every change to a apac1liability settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 16 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |

Owner: Underwriting team.
