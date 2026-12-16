# Emea1Cargo Endorsement

Every change to a emea1cargo endorsement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1cargo endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 16 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| container count | int | 5 |
| lien flag | bool | 1 |
| created by | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |

Owner: Finance team.
