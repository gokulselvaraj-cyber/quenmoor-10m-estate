# Levant2Liability Commission

Every change to a levant2liability commission is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2liability commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 16 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Claims team.
