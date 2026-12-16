# Emea Inland Lineslip

Every change to a emea inland lineslip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea inland lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 16 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| container count | int | 5 |
| port of loading | str | 5 |
| approved flag | bool | 1 |

Owner: Underwriting team.
