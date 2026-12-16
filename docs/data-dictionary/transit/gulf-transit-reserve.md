# Gulf Transit Reserve

Every change to a gulf transit reserve is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf transit reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 12 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| currency code | code | 3 |
| effective date | date | 8 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Claims team.
