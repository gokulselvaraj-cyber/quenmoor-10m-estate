# Emea1Hull Container

Every change to a emea1hull container is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1hull container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 16 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
