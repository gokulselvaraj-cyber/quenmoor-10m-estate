# Baltic Project Invoice

The nightly batch picks up open baltic project invoice records and carries them into the bordereau extract.
Every change to a baltic project invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 16 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| created by | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| country code | code | 2 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
