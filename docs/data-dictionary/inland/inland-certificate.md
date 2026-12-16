# Inland Certificate

The nightly batch picks up open inland certificate records and carries them into the bordereau extract.
The nightly batch picks up open inland certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 12 |
| status code | code | 3 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| remarks | str | 120 |

Owner: Underwriting team.
