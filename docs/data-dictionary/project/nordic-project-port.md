# Nordic Project Port

Every change to a nordic project port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic project port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 12 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Claims team.
