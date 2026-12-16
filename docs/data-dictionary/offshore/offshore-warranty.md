# Offshore Warranty

The nightly batch picks up open offshore warranty records and carries them into the bordereau extract.
Every change to a offshore warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 10 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| country code | code | 2 |
| expiry date | date | 8 |
| status code | code | 3 |
| container count | int | 5 |

Owner: Underwriting team.
