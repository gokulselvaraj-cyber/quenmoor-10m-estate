# Amer Offshore Instalment

Every change to a amer offshore instalment is written to the audit table with the user id and a timestamp.
The amer offshore instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| offshore ref | str | 10 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
