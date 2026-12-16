# Amer Offshore Document

Every change to a amer offshore document is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer offshore document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 12 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| net amount | dec | 15 |

Owner: Reinsurance team.
