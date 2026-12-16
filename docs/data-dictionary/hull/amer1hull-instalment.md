# Amer1Hull Instalment

The nightly batch picks up open amer1hull instalment records and carries them into the bordereau extract.
Every change to a amer1hull instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 10 |
| priority | int | 3 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |

Owner: Underwriting team.
